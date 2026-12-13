#ifndef FILE_IO_H
#define FILE_IO_H

#include "rle.h"

char* read_text_file(const char* file_name);

int save_archive(const char* file_name, const CompressedData* cdata);

CompressedData* load_archive(const char* file_name);

long file_size(const char* file_name);

#endif
