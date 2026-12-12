#include "game.h"
#include "position.h"
#include "logger.h"

static bool position_is_out_of_bounds(Position position) {
    return position.x < 1 || position.x >= GRID_WIDTH - 1 ||
           position.y < 1 || position.y >= GRID_HEIGHT - 1;
}

static GameCollisionType get_movement_collision(
    const Game *game,
    SnakeMovement movement,
    bool grow)
{
    if (position_is_out_of_bounds(movement.head_position)) {
        return GAME_COLLISION_WALL;
    }

    if (snake_would_collide_with_self(
        &game->snake,
        movement.head_position,
        grow
    )) {
        return GAME_COLLISION_SELF;
    }

    return GAME_COLLISION_NONE;
}

void game_init(Game *game) {
    logger_info("Initializing game.");
    *game = (Game) { 
        .state = GAME_RUNNING,
        .highscore = highscore_load()
    };
    snake_init(&game->snake);
    food_init(&game->food, &game->snake);
}

void game_process(Game *game, const InputState *input) {
    if (input->restart_pressed) {
        logger_info("Restarting game.");
        game_init(game);
        return;
    }

    if (game->state == GAME_OVER) {
        return;
    }

    SnakeMovement movement = snake_get_next_movement(
        &game->snake,
        input->direction
    );

    bool grow = position_equal(
        movement.head_position,
        game->food.position
    );

    GameCollisionType collision = get_movement_collision(game, movement, grow);
    if (collision != GAME_COLLISION_NONE) {
        const char *reason = collision == GAME_COLLISION_WALL
            ? "hit the wall"
            : "collided with itself";

        logger_info(
            "Game Over: Snake %s at position (%d, %d).",
            reason,
            movement.head_position.x,
            movement.head_position.y
        );

        game->state = GAME_OVER;
        return;
    }

    snake_move(&game->snake, movement, grow);

    if (grow) {
        logger_info("Snake ate food at position (%d, %d).", game->food.position.x, game->food.position.y);
        game -> score++;
        game->highscore = highscore_update(game->highscore, game->score);
        food_place_random(&game->food, &game->snake);
    }
}
