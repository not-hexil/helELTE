#include <stdlib.h>
#include "rle.h"

// Initializes an empty CompressedData
CompressedData* create_compressed_data(void)
{
    CompressedData* cdata = malloc(sizeof(CompressedData));
    if (cdata == NULL) {
        return NULL;
    }
    cdata->block_count = 0;
    cdata->checksum = 0;
    cdata->blocks = NULL;
    return cdata;
}

// Adds one block of character,count pair to the dybamic blocks array
int add_block(CompressedData* cdata, char character, int count)
{
    RleBlock* resized_blocks = realloc(cdata->blocks, (cdata->block_count + 1) * sizeof(RleBlock));
    RleBlock* new_block;
    if (resized_blocks == NULL) {
        return -1;
    }
    cdata->blocks = resized_blocks;
    new_block = cdata->blocks + cdata->block_count;
    new_block->character = character;
    new_block->count = count;
    cdata->block_count++;
    return 0;
}

// Converts a string  to RLE encoded CompressedData
CompressedData* compress(const char* raw_text)
{
    CompressedData* cdata = create_compressed_data();
    const char* read_ptr = raw_text;

    if (cdata == NULL) {
        return NULL;
    }
    while (*read_ptr != '\0') {
        char running_char = *read_ptr;
        int run_length = 0;
        while (*read_ptr == running_char) {
            run_length++;
            read_ptr++;
        }
        if (add_block(cdata, running_char, run_length) != 0) {
            free_compressed_data(cdata);
            return NULL;
        }
    }
    cdata->checksum = calculate_checksum(cdata);
    return cdata;
}

// Computes checksum over the array of blocks
unsigned int calculate_checksum(const CompressedData* cdata)
{
    unsigned long long checksum = 0;
    const RleBlock* block_ptr = cdata->blocks;
    const RleBlock* blocks_end = cdata->blocks + cdata->block_count;

    for (; block_ptr < blocks_end; block_ptr++) {
        checksum = checksum * 31;
        checksum = checksum + (unsigned int)(unsigned char)block_ptr->character + (unsigned int)block_ptr->count;
        checksum = checksum % 1000000007;
    }
    return (unsigned int)checksum;
}

// Converts the RLE enconded CompressedData to a decoded plain string
char* decompress(const CompressedData* cdata)
{
    size_t unpacked_length = 0;
    const RleBlock* block_ptr;
    const RleBlock* blocks_end = cdata->blocks + cdata->block_count;
    char* dcdata;
    char* write_ptr;

    // Determine the length of the decompressed string
    for (block_ptr = cdata->blocks; block_ptr < blocks_end; block_ptr++) {
        unpacked_length += (size_t)block_ptr->count;
    }
    dcdata = malloc(unpacked_length + 1);
    if (dcdata == NULL) {
        return NULL;
    }
    write_ptr = dcdata;
    // Decodes the CompressedData to string
    for (block_ptr = cdata->blocks; block_ptr < blocks_end; block_ptr++) {
        for (int i = 0; i < block_ptr->count; i++) {
            *write_ptr++ = block_ptr->character;
        }
    }
    *write_ptr = '\0';
    return dcdata;
}

// Frees memory by deallocating a CompressedData
void free_compressed_data(CompressedData* cdata)
{
    if (cdata != NULL) {
        free(cdata->blocks);
        free(cdata);
    }
}
