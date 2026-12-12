#include <time.h>

#include "timer.h"

#define TARGET_FPS 2
#define FRAME_NS (1000000000L / TARGET_FPS)

static struct timespec frame_start;

static long get_elapsed_ns(void)
{
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &now);

    return (now.tv_sec - frame_start.tv_sec) * 1000000000L
         + (now.tv_nsec - frame_start.tv_nsec);
}

void timer_init(void) {
    clock_gettime(CLOCK_MONOTONIC, &frame_start);
}

void timer_end_frame(void)
{
    long elapsed_ns = get_elapsed_ns();
    long remaining_ns = FRAME_NS - elapsed_ns;

    if (remaining_ns <= 0) {
        return;
    }

    struct timespec delay = {
        .tv_sec = remaining_ns / 1000000000L,
        .tv_nsec = remaining_ns % 1000000000L
    };

    nanosleep(&delay, NULL);

    clock_gettime(CLOCK_MONOTONIC, &frame_start);
}
