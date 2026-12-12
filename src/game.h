#ifndef GAME_H
#define GAME_H

#include "snake.h"
#include "food.h"

typedef struct {
    Snake snake;
    Food food;
} Game;

void game_init(Game *game);
void game_process(Game *game);

#endif
