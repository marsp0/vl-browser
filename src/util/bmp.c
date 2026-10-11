/*
 * Notes
 * 
 */

/********************/
/*     includes     */
/********************/

#include "bmp.h"

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#include "file.h"

/********************/
/*      defines     */
/********************/

#define BUF_CAP 2048
#define TMP_CAP 36

/********************/
/* static variables */
/********************/

static unsigned char buf[BUF_CAP]   = { 0 };
static uint32_t buf_cur             = BUF_CAP;
static uint32_t buf_size            = BUF_CAP;
static unsigned char tmp[36]         = { 0 };
static uint32_t tmp_size            = 0;
static FILE* file                   = 0;
static uint32_t file_offset         = 0;
static uint32_t file_size           = 0;
static bool is_eof                  = false;

/********************/
/* static functions */
/********************/

void read_bytes(uint32_t amount)
{
    assert(amount == 2 || amount == 4 || amount == 36);

    tmp_size = 0;

    while (tmp_size < amount)
    {
        if (buf_cur == BUF_CAP)
        {
            buf_size = (uint32_t)fread(buf, 1, BUF_CAP, file);
            if (buf_size != BUF_CAP || feof(file)) { is_eof = true; }

            buf_cur = 0;
        }

        tmp[tmp_size++] = buf[buf_cur++];
    }

    file_offset += amount;
}

/********************/
/* public functions */
/********************/

bmp_image_t* bmp_new(const unsigned char* path)
{
    bmp_image_t* bmp    = malloc(sizeof(bmp_image_t));
    file                = fopen(path, "rb");
    file_offset         = 0;

    assert(file && "Missing font atlas");

    // assert signature
    read_bytes(2);
    assert(tmp[0] == 0x42 && tmp[1] == 0x4D);

    read_bytes(4);
    file_size = le_bytes_uint32(tmp, tmp_size);

    // reserved
    read_bytes(4);

    // pixel data offset
    read_bytes(4);
    uint32_t p_offset = le_bytes_uint32(tmp, tmp_size);
    assert(&p_offset);

    // header values + assert latest bmp version header BITMAPV5HEADER
    read_bytes(4);
    uint32_t h_size = le_bytes_uint32(tmp, tmp_size);
    assert(h_size == 124);

    read_bytes(4);
    int32_t w = le_bytes_int32(tmp, tmp_size);
    printf("w: %d\n", w);

    read_bytes(4);
    int32_t h = le_bytes_int32(tmp, tmp_size);
    // h > 0 - bottom up
    // h < 0 - top down
    assert(h > 0);
    printf("h: %d\n", h);

    // color planes
    read_bytes(2);
    uint32_t color_planes = le_bytes_uint32(tmp, tmp_size);
    assert(color_planes == 1);

    // bpp
    read_bytes(2);
    uint32_t bpp = le_bytes_uint32(tmp, tmp_size);
    assert(bpp == 32);

    // cmp
    read_bytes(4);
    uint32_t cmp = le_bytes_uint32(tmp, tmp_size);
    assert(cmp == 3);

    // img size
    read_bytes(4);
    uint32_t img_size = le_bytes_uint32(tmp, tmp_size);
    assert(img_size == (uint32_t)(w * h) * 4U );

    // x and y pixels/meter
    read_bytes(4);
    read_bytes(4);

    // colors in palette
    read_bytes(4);
    uint32_t c_palette = le_bytes_uint32(tmp, tmp_size);
    assert(c_palette == 0);

    // important colors
    read_bytes(4);
    uint32_t important_cols = le_bytes_uint32(tmp, tmp_size);
    assert(important_cols == 0);

    // red mask
    read_bytes(4);
    uint32_t rm = le_bytes_uint32(tmp, tmp_size);
    assert(rm == 0x00FF0000);

    // green mask
    read_bytes(4);
    uint32_t gm = le_bytes_uint32(tmp, tmp_size);
    assert(gm == 0x0000FF00);

    // blue mask
    read_bytes(4);
    uint32_t bm = le_bytes_uint32(tmp, tmp_size);
    assert(bm == 0x000000FF);

    // alpha mask
    read_bytes(4);
    uint32_t am = le_bytes_uint32(tmp, tmp_size);
    assert(am == 0xFF000000);

    // color space type - sRGB
    read_bytes(4);
    uint32_t cst = le_bytes_uint32(tmp, tmp_size);
    assert(cst == 0x73524742);

    read_bytes(36);     // endpoints
    read_bytes(4);      // gamma red
    read_bytes(4);      // gamma green
    read_bytes(4);      // gamma blue
    read_bytes(4);      // intent
    read_bytes(4);      // profile data
    read_bytes(4);      // profile size
    read_bytes(4);      // reserved

    uint32_t read       = 0;
    uint32_t data_size  = (uint32_t)w * (uint32_t)h * 4;
    unsigned char* data = malloc(sizeof(char) * data_size);

    for (uint32_t i = buf_cur; i < BUF_CAP; i++)
    {
        data[read] = buf[i];
        read++;
    }

    uint32_t bytes_read = (uint32_t)fread(&data[read], sizeof(char), data_size - read, file);
    assert(bytes_read == data_size - read);

    fclose(file);
    file = NULL;

    return bmp;
}


void bmp_free(bmp_image_t* bmp)
{
    free(bmp->data);
    free(bmp);
}
