#pragma once

typedef struct font_glyph_t font_glyph_t;
typedef struct text_layout_t text_layout_t;

void ASSERT_FONT_GLYPH(const font_glyph_t* a, const font_glyph_t* e);
void ASSERT_TEXT_LAYOUT(const text_layout_t* a, const text_layout_t* e);