/*
 * Notes
 * 
 */


/********************/
/*     includes     */
/********************/

#include "text.h"

#include <assert.h>

#include "text/font.h"
#include "util/utf8.h"

/********************/
/*      defines     */
/********************/


/********************/
/* static variables */
/********************/


/********************/
/* static functions */
/********************/


/********************/
/* public functions */
/********************/

void text_init()
{
    font_init();
}


text_layout_t text_layout(const unsigned char* buf, const uint32_t buf_size)
{
    text_layout_t layout = { 0 };

    uint32_t cur = 0;
    uint32_t cp = 0;
    while (cur < buf_size)
    {
        if (layout.glyphs_size >= TEXT_LAYOUT_MAX_SIZE)
        {
            return layout;
        }

        int32_t bytes = utf8_decode(buf, buf_size, cur, &cp);

        if (bytes <= 0)
        {
            layout.glyphs[layout.glyphs_size] = font_glyph_get(0xFFFD);
            layout.glyphs_size++;
            return layout;
        }

        cur += (uint32_t)bytes;
        layout.glyphs[layout.glyphs_size] = font_glyph_get(cp);
        layout.glyphs_size++;
    }

    return layout;
}


void text_draw(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y)
{
    assert(buf);
    assert(buf_size);
    assert(x);
    assert(y);
}


void text_draw_simple(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y)
{
    text_layout(buf, buf_size);
    text_draw(buf, buf_size, x, y);
}


void text_free()
{
    font_free();
}
