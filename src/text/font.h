#pragma once

#include <stdint.h>

typedef struct font_glyph_t
{
    uint32_t cp;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
    int32_t x_offset;
    int32_t y_offset;
    int32_t x_advance;
} font_glyph_t;

void                font_init();
const font_glyph_t* font_glyph_get(uint32_t cp);
uint32_t            font_atlas_get();
void                font_free();
