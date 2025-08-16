[README.md](https://github.com/user-attachments/files/21814934/README.md)
### **File Fragmentation and Reconstruction in C**
This project demonstrates how to fragment a file into blocks, shuffle them, and then reconstruct the original file using metadata stored in a structured format. It’s a simplified model of how some file systems handle data storage and retrieval.


Features
* Breaks any input file into fixed-size blocks (default BLOCKSIZE = 4096 bytes)
* Stores file metadata (filenode) including: File name ,File size



Number of blocks
* Block pointers (mapping shuffled blocks to their positions)
* Randomly shuffles blocks to simulate non-sequential storage
* Reconstructs the original file from the shuffled blocks using stored metadata



File Structure

*filenode struct*

*typedef struct filenode {*

    *char name\[100];       // Original file name*

    *int numblocks;        // Total number of blocks*

    *int size;             // Size of the original file in bytes*

    *int blockptrs\[1000];  // Array storing the shuffled block positions*

*} filenode;*


This struct acts as metadata to reconstruct the file.
Files
========

break.c
Splits an input file into blocks

Randomly shuffles blocks
Writes the shuffled blocks along with the filenode metadata to an output file 

reconstruct.c
* Reads the filenode metadata from the output file of break.c
* Uses block pointers to read and write blocks in the correct order
* Reconstructs the original file exactly



**Usage**

>Compile

>gcc break.c -o break

>gcc reconstruct.c -o reconstruct

Run



Break a file into shuffled blocks:
./break input\_file handout

input\_file → File to be fragmented

handout → Output file containing metadata + shuffled blocks



Reconstruct the file:
./reconstruct handout
Recreates the original file using the metadata in handout



How it Works
Fragmentation:
* File is read block by block into memory (buffer)
* Randomized block pointers are generated
* Blocks are written to the output file at positions determined by block pointers



Reconstruction:
Metadata is read from the output file



For each block pointer:
* Seek to the block’s position in the shuffled file
* Read the block into memory
* Write it to the reconstructed output file in proper order



Key Concepts

* Block-based storage: Files are split into fixed-size blocks, similar to real file systems.
* Pointers and metadata: Block positions are stored in a struct to allow reassembly.
* File I/O in C: Demonstrates fopen, fread, fwrite, fseek, and binary file manipulation.
* Memory buffers: Used to temporarily store block data during reading and writing.
* Shuffling: Randomizes block order to simulate non-contiguous storage.



Example

\# Split file
./break sample.txt handout


\# Reconstruct file
./reconstruct handout



sample.txt will be reconstructed exactly from the shuffled blocks.



Applications

* Understanding file system block management
* 
* Learning about file metadata and binary file I/O
* 
* Simulating data fragmentation and reconstruction techniques
* 



Author - Kavya Saraboju

