#include "test_text.h"

#include <stdio.h>
#include <assert.h>

#include "text/text.h"
#include "text/font.h"

#include "test_utils.h"
#include "text/test_text_utils.h"

static void test_text_layout_ascii()
{
    const unsigned char txt[] = "sample text";
    text_layout_t a = text_layout(txt, sizeof(txt) - 1);

    text_layout_t e = { 0 };
    e.glyphs[0] = font_glyph_get('s');
    e.glyphs[1] = font_glyph_get('a');
    e.glyphs[2] = font_glyph_get('m');
    e.glyphs[3] = font_glyph_get('p');
    e.glyphs[4] = font_glyph_get('l');
    e.glyphs[5] = font_glyph_get('e');
    e.glyphs[6] = font_glyph_get(' ');
    e.glyphs[7] = font_glyph_get('t');
    e.glyphs[8] = font_glyph_get('e');
    e.glyphs[9] = font_glyph_get('x');
    e.glyphs[10] = font_glyph_get('t');
    e.glyphs_size = 11;

    ASSERT_TEXT_LAYOUT(&a, &e);
}


static void test_text_layout_cyrillic()
{
    const unsigned char txt[] = {0xd0, 0x92,    // В
                                 0xd0, 0xb0,    // а
                                 0xd1, 0x81,    // с
                                 0xd0, 0xb8,    // и
                                 0xd0, 0xbb,    // л
                                 0x20,          // 
                                 0xd0, 0x9b,    // Л
                                 0xd0, 0xb5,    // е
                                 0xd0, 0xb2,    // в
                                 0xd1, 0x81,    // с
                                 0xd0, 0xba,    // к
                                 0xd0, 0xb8};   // и
    text_layout_t a = text_layout(txt, sizeof(txt));

    text_layout_t e = { 0 };
    e.glyphs[0] = font_glyph_get(0x0412);
    e.glyphs[1] = font_glyph_get(0x0430);
    e.glyphs[2] = font_glyph_get(0x0441);
    e.glyphs[3] = font_glyph_get(0x0438);
    e.glyphs[4] = font_glyph_get(0x043b);
    e.glyphs[5] = font_glyph_get(0x20);
    e.glyphs[6] = font_glyph_get(0x041b);
    e.glyphs[7] = font_glyph_get(0x0435);
    e.glyphs[8] = font_glyph_get(0x0432);
    e.glyphs[9] = font_glyph_get(0x0441);
    e.glyphs[10] = font_glyph_get(0x043a);
    e.glyphs[11] = font_glyph_get(0x0438);
    e.glyphs_size = 12;

    ASSERT_TEXT_LAYOUT(&a, &e);
}


static void test_text_layout_invalid_string()
{
    const unsigned char txt[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    text_layout_t a = text_layout(txt, sizeof(txt));

    text_layout_t e = { 0 };
    e.glyphs[0] = font_glyph_get(9647);
    e.glyphs_size = 1;

    ASSERT_TEXT_LAYOUT(&a, &e);
}


void test_text()
{
    TEST_CASE(test_text_layout_ascii);
    TEST_CASE(test_text_layout_cyrillic);
    TEST_CASE(test_text_layout_invalid_string);
}