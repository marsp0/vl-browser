#include "test_time.h"

#include "test_utils.h"

#include "util/time.h"

static void test_time_sequential()
{
    timestamp_t start = time_now();
    timestamp_t end = time_now();

    ASSERT_TRUE(end > start);
}


void test_time()
{
    TEST_CASE(test_time_sequential);
}