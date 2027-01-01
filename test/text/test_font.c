#include "test_font.h"

#include "test_utils.h"

#include <stdio.h>
#include <assert.h>

#include "text/font.h"


static void test_font_get_glyph_ascii()
{
    // codepoint - 'a'
    uint32_t cp = 97;
    const font_glyph_t* a = font_get_glyph(cp);
    font_glyph_t e = { .cp = 97, .x = 98, .y = 1497, .width = 34, .height = 42, .x_offset = 4, .y_offset = 32, .x_advance = 44 };

    ASSERT_EQUAL(a->cp, e.cp);
    ASSERT_EQUAL(a->x, e.x);
    ASSERT_EQUAL(a->y, e.y);
    ASSERT_EQUAL(a->width, e.width);
    ASSERT_EQUAL(a->height, e.height);
    ASSERT_EQUAL(a->x_offset, e.x_offset);
    ASSERT_EQUAL(a->y_offset, e.y_offset);
    ASSERT_EQUAL(a->x_advance, e.x_advance);
}


static void test_font_get_glyph_cyrillic()
{
    // codepoint - 'И'
    uint32_t cp = 1048;
    const font_glyph_t* a = font_get_glyph(cp);
    font_glyph_t e = { .cp = 1048, .x = 996, .y = 1287, .width = 33, .height = 52, .x_offset = 5, .y_offset = 21, .x_advance = 44 };

    ASSERT_EQUAL(a->cp, e.cp);
    ASSERT_EQUAL(a->x, e.x);
    ASSERT_EQUAL(a->y, e.y);
    ASSERT_EQUAL(a->width, e.width);
    ASSERT_EQUAL(a->height, e.height);
    ASSERT_EQUAL(a->x_offset, e.x_offset);
    ASSERT_EQUAL(a->y_offset, e.y_offset);
    ASSERT_EQUAL(a->x_advance, e.x_advance);
}


static void test_font_get_glyph_greek()
{
    // codepoint - 'u+1F86'
    uint32_t cp = 8070;
    const font_glyph_t* a = font_get_glyph(cp);
    font_glyph_t e = { .cp = 8070, .x=1354, .y=111, .width=37, .height=76, .x_offset=3, .y_offset=11, .x_advance=44 };

    ASSERT_EQUAL(a->cp, e.cp);
    ASSERT_EQUAL(a->x, e.x);
    ASSERT_EQUAL(a->y, e.y);
    ASSERT_EQUAL(a->width, e.width);
    ASSERT_EQUAL(a->height, e.height);
    ASSERT_EQUAL(a->x_offset, e.x_offset);
    ASSERT_EQUAL(a->y_offset, e.y_offset);
    ASSERT_EQUAL(a->x_advance, e.x_advance);
}


static void test_font_get_glyph_invalid()
{
    // invalid codepoint
    uint32_t cp = 0xFFFFFF;
    const font_glyph_t* a = font_get_glyph(cp);
    font_glyph_t e = { .cp = 9647, .x=951, .y=1541, .width=23, .height=41, .x_offset=9, .y_offset=32, .x_advance=44 };

    ASSERT_EQUAL(a->cp, e.cp);
    ASSERT_EQUAL(a->x, e.x);
    ASSERT_EQUAL(a->y, e.y);
    ASSERT_EQUAL(a->width, e.width);
    ASSERT_EQUAL(a->height, e.height);
    ASSERT_EQUAL(a->x_offset, e.x_offset);
    ASSERT_EQUAL(a->y_offset, e.y_offset);
    ASSERT_EQUAL(a->x_advance, e.x_advance);
}


void test_font()
{
    TEST_CASE(test_font_get_glyph_ascii);
    TEST_CASE(test_font_get_glyph_cyrillic);
    TEST_CASE(test_font_get_glyph_greek);
    TEST_CASE(test_font_get_glyph_invalid);
}