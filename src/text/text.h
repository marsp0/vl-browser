#pragma once

#include <stdint.h>

#define TEXT_LAYOUT_MAX_SIZE 64

typedef struct font_glyph_t font_glyph_t;

typedef struct text_layout_t
{
    const font_glyph_t* glyphs[TEXT_LAYOUT_MAX_SIZE];
    uint32_t            glyphs_size;
} text_layout_t;


void           text_init();
text_layout_t  text_layout(const unsigned char* buf, const uint32_t buf_size);
void           text_draw(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y);
void           text_draw_simple(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y);
void           text_free();