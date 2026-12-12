#include "game.h"

void game_init(Game *game) {
    snake_init(&game->snake);
    food_init(&game->food, &game->snake);
}

void game_process(Game *game, const InputState *input) {
    snake_process(&game->snake, input->direction, false);
}
