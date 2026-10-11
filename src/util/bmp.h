#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    BMP_IMAGE_CMP_TYPE_BI_RGB,
    BMP_IMAGE_CMP_TYPE_RLE8,
    BMP_IMAGE_CMP_TYPE_RLE4,
    BMP_IMAGE_CMP_TYPE_BI_BITFIELDS,
} bmp_image_cmp_type_e;

typedef struct
{
    int32_t                 width;
    int32_t                 height;
    int32_t                 bpp;
    bmp_image_cmp_type_e    cmp;
    unsigned char*          data;
} bmp_image_t;

bmp_image_t*    bmp_new(const unsigned char* path);
void            bmp_free(bmp_image_t* bmp);