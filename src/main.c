#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "timer.h"
#include "game.h"
#include "renderer.h"
#include "logger.h"

int main(void) {
    srand((unsigned int)time(NULL));
    logger_init();

    renderer_init();
    atexit(renderer_cleanup);
    timer_init();

    Game game;
    game_init(&game);

    while (true) {
        renderer_render(&game);
        game_process(&game);
        timer_end_frame();
    }

    return 0;
}
