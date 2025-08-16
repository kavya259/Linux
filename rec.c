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
    if (argc != 3) {
        printf("Usage: ./reconstruct <handout_file> <output_file>\n");
        return 1;
    }

    FILE* handout_file = fopen(argv[1], "rb");
    FILE* output_file = fopen(argv[2], "wb");

    if (!handout_file || !output_file) {
        printf("Error opening files.\n");
        return 1;
    }

    // Search for the filenode corresponding to pic.jpg
    filenode file_info;
    while (fread(&file_info, sizeof(filenode), 1, handout_file) == 1) {
        if (strcmp(file_info.name, "pic.jpg") == 0) {
            break; // Found the filenode for pic.jpg
        }
    }

    // Reconstruct pic.jpg using the block pointers
    char buffer[BLOCKSIZE];
    for (int i = 0; i < file_info.numblocks; ++i) {
        fseek(handout_file, sizeof(filenode) + (file_info.blockptrs[i] * BLOCKSIZE), SEEK_SET);
        size_t bytes_read = fread(buffer, 1, BLOCKSIZE, handout_file);
        fwrite(buffer, 1, bytes_read, output_file);
    }

    printf("Reconstruction complete. %s has been reconstructed.\n", file_info.name);

    fclose(handout_file);
    fclose(output_file);

    return 0;
}
