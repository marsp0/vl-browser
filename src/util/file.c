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