#include <stdio.h>
#include <stdint.h>
#include <time.h>

#include "text/text.h"
#include "util/time.h"
#include "modules.h"
#include "platform/platform.h"
// #include "renderer/renderer.h"

int main()
{
    modules_init();
    platform_init();
    // renderer_init();
    text_init();

    timestamp_t start;
    timestamp_t end;
    timestamp_t diff;
    timestamp_t frame_time = 16 * MILLISECOND;
    struct timespec sleep_timer = { 0, 0 };

    while (platform_should_run())
    {
        start = time_now();

        platform_process_events();

        unsigned char txt[] = "sample text";
        text_draw_simple(txt, sizeof(txt), 100, 100);

        end = time_now();
        diff = end - start;

        if (frame_time > diff)
        {
            sleep_timer.tv_nsec = frame_time - diff;
            nanosleep(&sleep_timer, NULL);
        }
    }

    text_free();
    // renderer_free();
    platform_free();
    modules_free();
}