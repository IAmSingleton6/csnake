#include <stdio.h>
#include <stdbool.h>
#include "timer.h"

int main(void) {
    bool running = true;

    timer_init();

    while (running) {
        printf("Hello from C on macOS!\n");
        timer_end_frame();
    }

    return 0;
}
