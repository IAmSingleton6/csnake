#include "game.h"

void game_init(Game *game) {
    snake_init(&game->snake);
    food_init(&game->food, &game->snake);
}

void game_process(Game *game, InputState *input) {
    // Process game logic per frame
}
