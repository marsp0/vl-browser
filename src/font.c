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

#include "util/utf8.h"
#include "util/file.h"
#include "dom/hash_str.h"

/********************/
/*      defines     */
/********************/

#define UNKNOWN_ERROR   "Unknown symbol"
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

typedef struct
{
    uint32_t cp;
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
    int32_t x_offset;
    int32_t y_offset;
    int32_t x_advance;
} char_data_t;

typedef struct block_t
{
    uint32_t code_points[BLOCK_SIZE];
    char_data_t char_data[BLOCK_SIZE];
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

static const unsigned char txt_path[]   = "./fonts/fira-code-regular.txt";
// static const unsigned char bmp_path[] = "./fonts/fira-code-regular.bmp";

static unsigned char line[LINE_CAP]     = { 0 };
static uint32_t line_size               = 0;

/********************/
/* static functions */
/********************/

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


static char_data_t parse_char_data()
{
    char_data_t char_data   = { 0 };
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

                    if (attr_name == id)            { uint_field = &char_data.cp; state = PARSER_STATE_ATTR_VALUE_UINT; }
                    else if (attr_name == x)        { int_field = &char_data.x;         }
                    else if (attr_name == y)        { int_field = &char_data.y;         }
                    else if (attr_name == width)    { int_field = &char_data.width;     }
                    else if (attr_name == height)   { int_field = &char_data.height;    }
                    else if (attr_name == x_offset) { int_field = &char_data.x_offset;  }
                    else if (attr_name == y_offset) { int_field = &char_data.y_offset;  }
                    else if (attr_name == x_advance){ int_field = &char_data.x_advance; }
                    else                            { int_field = &tmp_int;             }
                }
                else
                {
                    assert(false && UNKNOWN_ERROR);
                }
                break;

            case PARSER_STATE_ATTR_VALUE_UINT:
                if (utf8_is_digit(c))
                {
                    tmp[tmp_size] = c;
                    tmp_size++;
                    assert(tmp_size < TMP_CAP);
                }
                else if (c == ' ' || c == '\n')
                {
                    state       = PARSER_STATE_DATA;
                    *uint_field = tmp_buf_to_uint();
                }
                else
                {
                    assert(false && UNKNOWN_ERROR);
                }
                break;

            case PARSER_STATE_ATTR_VALUE_INT:
                if (utf8_is_digit(c) || c == '-')
                {
                    tmp[tmp_size] = c;
                    tmp_size++;
                    assert(tmp_size < TMP_CAP);
                }
                else if (c == ' ' || c == '\n')
                {
                    state       = PARSER_STATE_DATA;
                    *int_field  = tmp_buf_to_int();
                }
                else
                {
                    assert(false && UNKNOWN_ERROR);
                }
                break;

            default:
                assert(false && UNKNOWN_ERROR);
                break;
        }

        if (consume) { cur++; }
    }

    return char_data;
}


static void font_init_data()
{
    FILE* file = fopen(txt_path, "r");
    bool is_eof = false;

    assert(file && "Default font data missing");

    is_eof = file_read_line(file, line, &line_size, LINE_CAP);

    while (line_size > 0 && !is_eof)
    {
        if (line[0] == 'c' && line[1] == 'h' && line[2] == 'a' && line[3] == 'r' && line[4] == ' ')
        {
            char_data_t char_data = parse_char_data();

            assert(&char_data);
        }

        is_eof = file_read_line(file, line, &line_size, LINE_CAP);
    }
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
    // font_init_atlas();
}


void font_free()
{
    
}
