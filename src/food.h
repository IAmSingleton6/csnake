#ifndef FOOD_H
#define FOOD_H

#include "position.h"
#include "snake.h"

typedef struct {
    Position position;
} Food;

void food_init(Food *food, const Snake *snake);
void food_place_random(Food *food, const Snake *snake);

#endif
