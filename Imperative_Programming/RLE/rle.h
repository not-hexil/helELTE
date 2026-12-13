#ifndef RLE_H
#define RLE_H

typedef struct RleBlock {
    char character;          // The repeated character
    int count;               // How many times it repeats consecutively
} RleBlock;

typedef struct CompressedData {
    int block_count;        // The current size of the dynamic array
    unsigned int checksum;  // The checksum protecting data integrity
    RleBlock* blocks;       // Dynamically allocated array of blocks
} CompressedData;

CompressedData* create_compressed_data(void);

int add_block(CompressedData* data, char character, int count);

CompressedData* compress(const char* raw_text);

char* decompress(const CompressedData* data);

unsigned int calculate_checksum(const CompressedData* data);

void free_compressed_data(CompressedData* data);

#endif
