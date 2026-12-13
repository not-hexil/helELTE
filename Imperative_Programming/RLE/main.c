#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rle.h"
#include "file_io.h"

// Checks whether the filename as .archive
static int is_archive_name(const char* file_name)
{
    const char* ext = ".archive";
    size_t name_len = strlen(file_name);
    size_t ext_len = strlen(ext);
    return name_len > ext_len && strcmp(file_name + name_len - ext_len, ext) == 0;
}

// Extracts a passed archive if checksum matches
static int extract_archive(const char* file_name)
{
    CompressedData* cdata = load_archive(file_name);
    char* dctext;

    if (cdata == NULL) {
        return EXIT_FAILURE;
    }
    dctext = decompress(cdata);
    free_compressed_data(cdata);
    if (dctext == NULL) {
        fprintf(stderr, "Error: decompression failed.\n");
        return EXIT_FAILURE;
    }
    printf("Archive OK. Content:\n%s\n", dctext);
    free(dctext);
    return EXIT_SUCCESS;
}

// Helper to create filename.archive
static char* make_archive_name(const char* file_name)
{
    const char* ext = ".archive";
    char* archive_name = malloc(strlen(file_name) + strlen(ext) + 1);
    if (archive_name != NULL) {
        strcpy(archive_name, file_name);
        strcat(archive_name, ext);
    }
    return archive_name;
}


static int rle_pipeline(const char* file_name, char** raw_text, CompressedData** cdata, char** archive_name, CompressedData** loaded_cdata, char** dctext)
{
    long original_size;
    long archive_size;

    // Read the file as string
    *raw_text = read_text_file(file_name);
    if (*raw_text == NULL) {
        return EXIT_FAILURE;
    }
    printf("Read %lu characters from '%s'.\n", (unsigned long)strlen(*raw_text), file_name);

    // Compress the string
    *cdata = compress(*raw_text);
    if (*cdata == NULL) {
        fprintf(stderr, "Error: compression failed.\n");
        return EXIT_FAILURE;
    }
    printf("Compressed into %d blocks, checksum: %u\n",
           (*cdata)->block_count, (*cdata)->checksum);

    // Write the compressedData to plain-text .archive
    *archive_name = make_archive_name(file_name);
    if (*archive_name == NULL) {
        fprintf(stderr, "Error: out of memory. Could not create .archive file!\n");
        return EXIT_FAILURE;
    }
    if (save_archive(*archive_name, *cdata) != 0) {
        return EXIT_FAILURE;
    }
    printf("Archive saved to '%s'.\n", *archive_name);

    // Read the archive and verify its not tampered
    *loaded_cdata = load_archive(*archive_name);
    if (*loaded_cdata == NULL) {
        return EXIT_FAILURE;
    }
    printf("Archive loaded, checksum OK.\n");

    // Decompress the archiive and verify it matches
    *dctext = decompress(*loaded_cdata);
    if (*dctext == NULL) {
        fprintf(stderr, "Error: decompression failed.\n");
        return EXIT_FAILURE;
    }
    if (strcmp(*raw_text, *dctext) != 0) {
        fprintf(stderr, "Error: decompressed text differs from the original!\n");
        return EXIT_FAILURE;
    }
    printf("Decompressed text matches the original.\n");

    // Statistics
    original_size = file_size(file_name);
    archive_size = file_size(*archive_name);
    if (original_size > 0 && archive_size >= 0) {
        printf("Original size:   %ld bytes\n", original_size);
        printf("Compressed size: %ld bytes\n", archive_size);
        printf("Compression ratio: %.2f%%\n", 100.0 * archive_size / original_size);
    }
    return EXIT_SUCCESS;
}

int main(int argc, char* argv[])
{
    // Dynamic init
    char* raw_text = NULL;
    char* archive_name = NULL;
    char* dctext = NULL;
    CompressedData* cdata = NULL;
    CompressedData* loaded_cdata = NULL;
    int status;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text_file>      (compress and verify)\n", argv[0]);
        fprintf(stderr, "       %s <file.archive>   (verify and extract)\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (is_archive_name(argv[1])) {
        return extract_archive(argv[1]);
    }

    // Execute the rle encoding/decoding pipeline
    status = rle_pipeline(argv[1], &raw_text, &cdata, &archive_name, &loaded_cdata, &dctext);

    free(raw_text);
    free(archive_name);
    free(dctext);
    free_compressed_data(cdata);
    free_compressed_data(loaded_cdata);
    return status;
}
