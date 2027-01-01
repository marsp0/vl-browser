#include "test_text.h"

#include "test_utils.h"

#include <stdio.h>
#include <assert.h>

#include "text/text.h"


static void test_text_layout_ascii()
{
    const unsigned char txt[] = "sample text string!?";
    assert(txt);
}


static void test_text_layout_cyrillic()
{

}


static void test_text_layout_invalid_string()
{

}


void test_text()
{
    TEST_CASE(test_text_layout_ascii);
    TEST_CASE(test_text_layout_cyrillic);
    TEST_CASE(test_text_layout_invalid_string);
}