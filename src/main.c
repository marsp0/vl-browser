#include <stdio.h>
#include <stdint.h>
#include <time.h>

#include "font.h"
#include "util/time.h"
#include "global_modules.h"

#include "platform/platform.h"

int main()
{
    // initialize modules that
    // - preallocate memory
    // - need to run code once
    global_modules_init();
    platform_init();
    font_init();

    timestamp_t start;
    timestamp_t end;
    timestamp_t diff;
    timestamp_t frame_time = 16 * MILLISECOND;
    struct timespec sleep_timer = { 0, 0 };

    while (platform_should_run())
    {
        start = time_now();

        platform_process_events();

        end = time_now();
        diff = end - start;

        if (frame_time > diff)
        {
            sleep_timer.tv_nsec = frame_time - diff;
            nanosleep(&sleep_timer, NULL);
        }
    }

    font_free();
    platform_free();
    global_modules_free();
}