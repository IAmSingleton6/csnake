#ifndef GAME_H
#define GAME_H

#include "snake.h"
#include "food.h"
#include "input.h"
#include "highscore.h"

typedef enum {
    GAME_COLLISION_NONE,
    GAME_COLLISION_WALL,
    GAME_COLLISION_SELF
} GameCollisionType;

typedef enum {
    GAME_RUNNING,
    GAME_OVER
} GameState;

typedef struct {
    Snake snake;
    Food food;
    GameState state;

    int score;
    int highscore;
} Game;

void game_init(Game *game);
void game_process(Game *game, const InputState *input);

#endif
