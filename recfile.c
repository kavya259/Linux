#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BLOCKSIZE 4096

typedef struct filenode {
    char name[100];
    int numblocks;
    int size;
    int blockptrs[1000];
} filenode;

void shuffle(int* ints, int size) {
    int temp, random_index;
    for (int i = size - 1; i > 0; i--) {
        random_index = rand() % (i + 1);
        temp = ints[i];
        ints[i] = ints[random_index];
        ints[random_index] = temp;
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: ./reconstruct <handout file>\n");
        return 1;
    }

    FILE* handout_file = fopen(argv[1], "rb");
    if (handout_file == NULL) {
        perror("Error opening handout file");
        return 1;
    }

    filenode file_info;

    // Read the struct information from handout
    if (fread(&file_info, sizeof(filenode), 1, handout_file) != 1) {
        perror("Error reading struct from handout");
        fclose(handout_file);
        return 1;
    }

    // Allocate memory for block data
    char* block_data = (char*)malloc(BLOCKSIZE);
    if (block_data == NULL) {
        perror("Error allocating memory");
        fclose(handout_file);
        return 1;
    }

    // Prepare array of block pointers
    int* block_ptrs = (int*)malloc(sizeof(int) * file_info.numblocks);
    if (block_ptrs == NULL) {
        perror("Error allocating memory");
        fclose(handout_file);
        free(block_data);
        return 1;
    }
    for (int i = 0; i < file_info.numblocks; i++) {
        block_ptrs[i] = i;
    }

    // Shuffle block pointers to simulate randomness
    srand(time(NULL));
    shuffle(block_ptrs, file_info.numblocks);

    // Reconstruct the file by reading blocks in the correct sequence
    FILE* output_file = fopen(file_info.name, "wb");
    if (output_file == NULL) {
        perror("Error creating output file");
        fclose(handout_file);
        free(block_data);
        free(block_ptrs);
        return 1;
    }

    for (int i = 0; i < file_info.numblocks; i++) {
        fseek(handout_file, sizeof(filenode) + BLOCKSIZE * file_info.blockptrs[block_ptrs[i]], SEEK_SET);
        size_t bytes_read = fread(block_data, 1, BLOCKSIZE, handout_file);
        if (bytes_read < BLOCKSIZE && ferror(handout_file)) {
            perror("Error reading block from handout");
            fclose(handout_file);
            fclose(output_file);
            free(block_data);
            free(block_ptrs);
            return 1;
        }
        fwrite(block_data, 1, bytes_read, output_file);
    }

    printf("File reconstructed successfully!\n");

    // Clean up
    fclose(handout_file);
    fclose(output_file);
    free(block_data);
    free(block_ptrs);

    return 0;
}
