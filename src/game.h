#ifndef GAME_H
#define GAME_H

#include "snake.h"
#include "food.h"
#include "input.h"

typedef struct {
    Snake snake;
    Food food;
} Game;

void game_init(Game *game);
void game_process(Game *game, const InputState *input);

#endif
