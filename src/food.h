#ifndef FOOD_H
#define FOOD_H

#include "position.h"

typedef struct {
    Position position;
} Food;

void food_init(Food *food);

#endif
