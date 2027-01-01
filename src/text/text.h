#pragma once

#include <stdint.h>

typedef struct
{
    uint32_t tmp;    
} text_layout_t;


void           text_init();
text_layout_t  text_layout(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y);
void           text_draw(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y);
void           text_draw_simple(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y);
void           text_free();