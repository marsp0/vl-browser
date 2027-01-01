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


text_layout_t text_layout(const unsigned char* buf, const uint32_t buf_size, const uint32_t x, const uint32_t y)
{
    text_layout_t layout = { 0 };
    assert(buf);
    assert(buf_size);
    assert(x);
    assert(y);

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
    text_layout(buf, buf_size, x, y);
    text_draw(buf, buf_size, x, y);
}


void text_free()
{
    font_free();
}
