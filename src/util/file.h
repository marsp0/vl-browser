#pragma once

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

bool        file_read_line(FILE* file, unsigned char* line, uint32_t* line_size, uint32_t max_size);
uint32_t    le_bytes_uint32(const unsigned char* tmp, uint32_t tmp_size);
int32_t     le_bytes_int32(const unsigned char* tmp, uint32_t tmp_size);