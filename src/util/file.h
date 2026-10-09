#pragma once

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

bool file_read_line(FILE* file, unsigned char* line, uint32_t* line_size, uint32_t max_size);