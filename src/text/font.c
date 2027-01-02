/*
 * Notes
 * 
 */

/********************/
/*     includes     */
/********************/

#include "font.h"

#include <assert.h>
#include <string.h>
#include <stdlib.h>

#include "util/bmp.h"
#include "util/utf8.h"
#include "util/file.h"
#include "dom/hash_str.h"

#include "platform/platform.h"

/********************/
/*      defines     */
/********************/

#define LINE_CAP        2048
#define TMP_CAP         100
#define BLOCK_SIZE      40

/********************/
/* static variables */
/********************/

typedef enum
{
    PARSER_STATE_DATA,
    PARSER_STATE_ATTR_NAME,
    PARSER_STATE_ATTR_VALUE_UINT,
    PARSER_STATE_ATTR_VALUE_INT,
} parser_state_e;

typedef struct block_t
{
    uint32_t code_points[BLOCK_SIZE];
    font_glyph_t glyphs[BLOCK_SIZE];
    struct block_t* next;
} block_t;

static hash_str_t id                    = 0;
static hash_str_t x                     = 0;
static hash_str_t y                     = 0;
static hash_str_t width                 = 0;
static hash_str_t height                = 0;
static hash_str_t x_offset              = 0;
static hash_str_t y_offset              = 0;
static hash_str_t x_advance             = 0;

static unsigned char tmp[TMP_CAP]       = { 0 };
static uint32_t tmp_size                = 0;

static const unsigned char txt_path[]   = "./data/fira-code-regular.txt";
static const unsigned char bmp_path[]   = "./data/fira-code-regular.bmp";

static bool is_eof                      = false;
static unsigned char line[LINE_CAP]     = { 0 };
static uint32_t line_size               = 0;

static font_glyph_t replacement         = { 0 };
static block_t* first                   = NULL;

static uint32_t tex_id                  = 0;

/********************/
/* static functions */
/********************/


void append_glyph(font_glyph_t* glyph)
{
    // find free block
    block_t* block = NULL;
    if (!first)
    {
        first = malloc(sizeof(block_t));
        memset(first, 0, sizeof(block_t));
        block = first;
    }
    else
    {
        block = first;
        while (block->next) { block = block->next; }
    }

    // find free index
    uint32_t idx = 0;
    for (uint32_t i = 0; i < BLOCK_SIZE; i++)
    {
        if (block->code_points[i] != 0) { continue; }

        idx = i;
        break;
    }

    block->code_points[idx] = glyph->cp;
    memcpy(&(block->glyphs[idx]), glyph, sizeof(font_glyph_t));
    idx++;

    if (idx == BLOCK_SIZE)
    {
        block_t* new = malloc(sizeof(block_t));
        memset(new, 0, sizeof(block_t));
        block->next = new;
    }
}


static void reset_tmp_buf()
{
    memset(tmp, 0, TMP_CAP);
    tmp_size = 0;
}


static uint32_t tmp_buf_to_uint()
{
    uint32_t n = 0;

    for (uint32_t i = 0; i < tmp_size; i++)
    {
        n = n * 10 + tmp[i] - 0x30;
    }

    return n;
}


static int32_t tmp_buf_to_int()
{
    int32_t n = 0;
    int32_t sign = 1;

    if (tmp[0] == '-') { sign = -1; }

    for (uint32_t i = tmp[0] == '-' ? 1 : 0; i < tmp_size; i++)
    {
        n = n * 10 + tmp[i] - 0x30;
    }

    return sign * n;
}


static font_glyph_t font_parse_glyph_data()
{
    font_glyph_t glyph      = { 0 };
    parser_state_e state    = PARSER_STATE_DATA;
    bool run                = true;
    uint32_t cur            = 5;
    bool consume            = true;
    unsigned char c         = 0;
    int32_t* int_field      = NULL;
    uint32_t* uint_field    = NULL;
    int32_t tmp_int         = 0;

    while (run && cur < line_size)
    {
        c       = line[cur];
        consume = true;

        switch(state)
        {
            case PARSER_STATE_DATA:
                if (utf8_is_alpha((uint32_t)c))
                {
                    reset_tmp_buf();
                    state = PARSER_STATE_ATTR_NAME;
                    consume = false;
                }
                break;

            case PARSER_STATE_ATTR_NAME:
                if (utf8_is_alpha((uint32_t)c))
                {
                    tmp[tmp_size] = c;
                    tmp_size++;
                    assert(tmp_size < TMP_CAP);
                }
                else if (c == '=')
                {
                    hash_str_t attr_name    = hash_str_new(tmp, tmp_size);
                    state                   = PARSER_STATE_ATTR_VALUE_INT;
                    reset_tmp_buf();

                    if (attr_name == id)            { uint_field = &glyph.cp; state = PARSER_STATE_ATTR_VALUE_UINT; }
                    else if (attr_name == x)        { int_field = &glyph.x;         }
                    else if (attr_name == y)        { int_field = &glyph.y;         }
                    else if (attr_name == width)    { int_field = &glyph.width;     }
                    else if (attr_name == height)   { int_field = &glyph.height;    }
                    else if (attr_name == x_offset) { int_field = &glyph.x_offset;  }
                    else if (attr_name == y_offset) { int_field = &glyph.y_offset;  }
                    else if (attr_name == x_advance){ int_field = &glyph.x_advance; }
                    else                            { int_field = &tmp_int;         }
                }
                else
                {
                
                }
                break;

            case PARSER_STATE_ATTR_VALUE_UINT:
                if (utf8_is_digit(c))
                {
                    tmp[tmp_size] = c;
                    tmp_size++;
                    assert(tmp_size < TMP_CAP);
                }
                else if (c == ' ' || c == '\n' || is_eof)
                {
                    state       = PARSER_STATE_DATA;
                    *uint_field = tmp_buf_to_uint();
                }
                else
                {
                
                }
                break;

            case PARSER_STATE_ATTR_VALUE_INT:
                if (c == '-')
                {
                

                    tmp[tmp_size] = c;
                    tmp_size++;
                }
                if (utf8_is_digit(c))
                {
                    tmp[tmp_size] = c;
                    tmp_size++;
                    assert(tmp_size < TMP_CAP);
                }
                else if (c == ' ' || c == '\n' || is_eof)
                {
                    state       = PARSER_STATE_DATA;
                    *int_field  = tmp_buf_to_int();
                }
                else
                {
                
                }
                break;

            default:
            
                break;
        }

        if (consume) { cur++; }
    }

    return glyph;
}


static void font_init_data()
{
    FILE* file = fopen(txt_path, "r");

    assert(file && "Default font data missing");

    is_eof = file_read_line(file, line, &line_size, LINE_CAP);

    while (line_size > 0)
    {
        if (line[0] == 'c' && line[1] == 'h' && line[2] == 'a' && line[3] == 'r' && line[4] == ' ')
        {
            font_glyph_t glyph = font_parse_glyph_data();
            append_glyph(&glyph);

            // todo: regenerage font to include actual replacement 0xfffd
            if (glyph.cp == 9647)
            {
                replacement = glyph;
            }
        }

        is_eof = file_read_line(file, line, &line_size, LINE_CAP);
    }

    fclose(file);
}


static void font_init_atlas()
{
    bmp_image_t* img = bmp_new(bmp_path);
    assert(img);

    glGenTextures(1, &tex_id);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img->width, img->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, img->data);

    free(img);
}

/********************/
/* public functions */
/********************/

void font_init()
{
    id                    = hash_str_new("id", 2);
    x                     = hash_str_new("x", 1);
    y                     = hash_str_new("y", 1);
    width                 = hash_str_new("width", 5);
    height                = hash_str_new("height", 6);
    x_offset              = hash_str_new("xoffset", 7);
    y_offset              = hash_str_new("yoffset", 7);
    x_advance             = hash_str_new("xadvance", 8);
    font_init_data();
    font_init_atlas();
}


const font_glyph_t* font_glyph_get(uint32_t cp)
{
    block_t* cur = first;
    font_glyph_t* glyphs = NULL;
    uint32_t* code_points = NULL;
    uint32_t idx = 0;

    while (cur)
    {
        if (cur->code_points[BLOCK_SIZE - 1] > cp) { break; }

        cur = cur->next;
    }

    if (!cur)
    {
        return &replacement;
    }

    glyphs      = cur->glyphs;
    code_points = cur->code_points;

    for (uint32_t i = 0; i < BLOCK_SIZE; i++)
    {
        if (code_points[i] == cp)
        {
            idx = i;
            break;
        }
    }

    return &glyphs[idx];
}


uint32_t font_get_atlas()
{
    return tex_id;
}


void font_free()
{
    if (!first) { return; }

    while (first)
    {
        block_t* b = first->next;
        free(first);
        first = b;
    }

    glDeleteTextures(1, &tex_id);
}
