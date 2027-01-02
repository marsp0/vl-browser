#include "text/test_text_utils.h"

#include <stdbool.h>

#include "text/font.h"
#include "text/text.h"

#include "test_utils.h"

void ASSERT_FONT_GLYPH(const font_glyph_t* a, const font_glyph_t* e)
{
    ASSERT_EQUAL(a->cp, e->cp);
    ASSERT_EQUAL(a->x, e->x);
    ASSERT_EQUAL(a->y, e->y);
    ASSERT_EQUAL(a->width, e->width);
    ASSERT_EQUAL(a->height, e->height);
    ASSERT_EQUAL(a->x_offset, e->x_offset);
    ASSERT_EQUAL(a->y_offset, e->y_offset);
    ASSERT_EQUAL(a->x_advance, e->x_advance);
}


void ASSERT_TEXT_LAYOUT(const text_layout_t* a, const text_layout_t* e)
{
    ASSERT_EQUAL(a->glyphs_size, e->glyphs_size);

    for (uint32_t i = 0; i < a->glyphs_size; i++)
    {
        ASSERT_FONT_GLYPH(a->glyphs[i], e->glyphs[i]);
    }
}