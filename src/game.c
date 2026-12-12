#include "game.h"
#include "position.h"

void game_init(Game *game) {
    snake_init(&game->snake);
    food_init(&game->food, &game->snake);
}

void game_process(Game *game, const InputState *input) {
    SnakeMovement movement = snake_get_next_movement(
        &game->snake,
        input->direction
    );

    bool grow = position_equal(
        movement.head_position,
        game->food.position
    );

    snake_move(&game->snake, movement, grow);

    if (grow) {
        food_place_random(&game->food, &game->snake);
    }
}
