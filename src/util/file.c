/*
 * Notes
 * 
 */

/********************/
/*     includes     */
/********************/

#include "file.h"

#include <assert.h>
#include <string.h>

/********************/
/*      defines     */
/********************/

#define BUF_CAP 2048

/********************/
/* static variables */
/********************/

static unsigned char buf[BUF_CAP]   = { 0 };
static uint32_t buf_cur             = 0;
static uint32_t buf_size            = 0;

/********************/
/* static functions */
/********************/


/********************/
/* public functions */
/********************/

bool file_read_line(FILE* file, unsigned char* line, uint32_t* line_size, uint32_t max_size)
{
    memset(buf, 0, BUF_CAP);
    memset(line, 0, max_size);

    buf_cur = 0;
    buf_size = (uint32_t)fread(buf, 1, BUF_CAP, file);

    while (buf_cur < buf_size)
    {
        if (buf_cur >= max_size) { assert(false && "Call to file_read_line failed, line too big"); }

        line[buf_cur] = buf[buf_cur];
        buf_cur++;
        if (buf[buf_cur - 1] == '\n') { break; }
    }

    *line_size = buf_cur;
    int32_t revert_bytes = (int32_t)buf_size - (int32_t)buf_cur;
    if (revert_bytes > 0) { fseek(file, -revert_bytes, SEEK_CUR); }

    return feof(file) != 0;
}


uint32_t le_bytes_uint32(const unsigned char* tmp, uint32_t tmp_size)
{
    if (tmp_size == 0 || tmp_size > 4) { return 0; }

    uint32_t n = 0;

    for (uint32_t i = 0; i < tmp_size; i++)
    {
        n += tmp[i] << (8 * i);
    }

    return n;
}


int32_t le_bytes_int32(const unsigned char* tmp, uint32_t tmp_size)
{
    if (tmp_size == 0 || tmp_size > 4) { return 0; }

    int32_t n = 0;

    for (uint32_t i = 0; i < tmp_size - 1; i++)
    {
        n += tmp[i] << (8 * i);
    }

    unsigned char c = tmp[tmp_size];
    uint8_t sign = c & 0x80;
    n += (c & 0x7f) << ((tmp_size - 1) * 8);

    return sign == 0 ? n : -n;
}
