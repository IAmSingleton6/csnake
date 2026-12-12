#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "timer.h"
#include "game.h"
#include "renderer.h"
#include "logger.h"
#include "input.h"

int main(void) {
    srand((unsigned int)time(NULL));
    logger_init();
    timer_init();
    input_init();
    atexit(input_cleanup);

    renderer_init();
    atexit(renderer_cleanup);

    Game game;
    game_init(&game);

    while (true) {
        InputState input = input_process();

        game_process(&game, &input);
        renderer_render(&game);
        
        timer_end_frame();
    }

    return 0;
}
