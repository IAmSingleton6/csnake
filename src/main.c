#include <stdbool.h>
#include <stdlib.h>

#include "timer.h"
#include "game.h"
#include "renderer.h"

int main(void) {
    bool running = true;

    renderer_init();
    atexit(renderer_cleanup);
    timer_init();

    Game game;
    game_init(&game);

    while (running) {
        renderer_render(&game);
        game_process(&game);
        timer_end_frame();
    }

    return 0;
}
