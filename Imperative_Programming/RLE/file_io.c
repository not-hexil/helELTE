#include <stdio.h>
#include <stdlib.h>
#include "file_io.h"

// Reads a file of arbitrary length using array with dynamically allocated memory, later shrunk to exact size (including terminating char)
char* read_text_file(const char* file_name)
{
    FILE* fp = fopen(file_name, "rb"); // binary read to avoid windows/unix newline mismatch
    size_t capacity = 16;
    size_t length = 0;
    char* buffer;
    char* trimmed_buffer;
    int ch;

    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'.\n", file_name);
        return NULL;
    }
    buffer = malloc(capacity);
    if (buffer == NULL) {
        fprintf(stderr, "Error: out of memory. Could not allocate buffer!\n");
        fclose(fp);
        return NULL;
    }
    while ((ch = fgetc(fp)) != EOF) {
        if (length + 1 >= capacity) {
            char* resized_buffer = realloc(buffer, capacity * 2);
            if (resized_buffer == NULL) {
                fprintf(stderr, "Error: out of memory. Could not increase buffer!\n");
                free(buffer);
                fclose(fp);
                return NULL;
            }
            buffer = resized_buffer;
            capacity *= 2;
        }
        *(buffer + length++) = (char)ch;
    }
    fclose(fp);

    if (length == 0) {
        fprintf(stderr, "Error: file '%s' is empty.\n", file_name);
        free(buffer);
        return NULL;
    }
    *(buffer + length) = '\0';
    trimmed_buffer = realloc(buffer, length + 1);
    return trimmed_buffer != NULL ? trimmed_buffer : buffer;
}

//Saves the CompressData struct as plaintext .archive
int save_archive(const char* file_name, const CompressedData* cdata)
{
    FILE* fp = fopen(file_name, "w");
    const RleBlock* block_ptr;
    const RleBlock* blocks_end = cdata->blocks + cdata->block_count;

    if (fp == NULL) {
        fprintf(stderr, "Error: cannot create archive '%s'.\n", file_name);
        return -1;
    }
    fprintf(fp, "HEADER: %d;CS:%u\n", cdata->block_count, cdata->checksum);
    for (block_ptr = cdata->blocks; block_ptr < blocks_end; block_ptr++) {
        fprintf(fp, "%d;%d\n", (unsigned char)block_ptr->character, block_ptr->count);
    }
    fclose(fp);
    return 0;
}

//Reconstructs .archive to CompressedData struct, ensuring checksum match
CompressedData* load_archive(const char* file_name)
{
    FILE* fp = fopen(file_name, "r");
    CompressedData* cdata;
    int expected_blocks;

    if (fp == NULL) {
        fprintf(stderr, "Error: cannot open archive '%s'.\n", file_name);
        return NULL;
    }
    cdata = create_compressed_data();
    if (cdata == NULL) {
        fprintf(stderr, "Error: out of memory.\n");
        fclose(fp);
        return NULL;
    }
    if (fscanf(fp, " HEADER: %d;CS:%u", &expected_blocks, &cdata->checksum) != 2 || expected_blocks < 0) {
        fprintf(stderr, "Error: invalid archive header.\n");
        free_compressed_data(cdata);
        fclose(fp);
        return NULL;
    }
    for (int i = 0; i < expected_blocks; i++) {
        int ascii_code;
        int count;
        if (fscanf(fp, "%d;%d", &ascii_code, &count) != 2 || ascii_code < 0 || ascii_code > 255 || count <= 0) {
            fprintf(stderr, "Error: invalid block #%d in archive.\n", i + 1);
            free_compressed_data(cdata);
            fclose(fp);
            return NULL;
        }
        if (add_block(cdata, (char)ascii_code, count) != 0) {
            fprintf(stderr, "Error: out of memory. Could not add further blocks!\n");
            free_compressed_data(cdata);
            fclose(fp);
            return NULL;
        }
    }
    fclose(fp);

    if (calculate_checksum(cdata) != cdata->checksum) {
        fprintf(stderr, "Checksum mismatch. Archive tampering detected! Decompression refuse.\n");
        free_compressed_data(cdata);
        return NULL;
    }
    return cdata;
}

// Helper function to determine file size
long file_size(const char* file_name)
{
    FILE* fp = fopen(file_name, "rb"); // binary mode to readh te file size in bytes
    long size;
    if (fp == NULL) {
        return -1;
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fclose(fp);
    return size;
}
