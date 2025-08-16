#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCKSIZE 4096

typedef struct filenode {
    char name[100];
    int numblocks;
    int size;
    int blockptrs[1000];
} filenode;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: ./reconstruct <handout_file>\n");
        return 1;
    }

    FILE* handout_file = fopen(argv[1], "rb");

    if (!handout_file) {
        printf("Error opening handout file.\n");
        return 1;
    }

    // Read the handout file
    filenode file_info;
    while (fread(&file_info, sizeof(filenode), 1, handout_file) == 1) {
        // Create a file with the name extracted from the handout file
        FILE* output_file = fopen(file_info.name, "wb");
        if (!output_file) {
           // printf("Error creating output file.\n");
            fclose(handout_file);
            return 1;
        }

        // Reconstruct the file using the block pointers
        char buffer[BLOCKSIZE];
        for (int i = 0; i < file_info.numblocks; ++i) {
            fseek(handout_file, sizeof(filenode) + (file_info.blockptrs[i] * BLOCKSIZE), SEEK_SET);
            size_t bytes_read = fread(buffer, 1, BLOCKSIZE, handout_file);
            fwrite(buffer, 1, bytes_read, output_file);
        }

        printf("Reconstruction complete. %s has been reconstructed.\n", file_info.name);

        fclose(output_file);
    }

    fclose(handout_file);

    return 0;
}
