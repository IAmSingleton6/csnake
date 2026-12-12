#ifndef SNAKE_H
#define SNAKE_H

#include <stdbool.h>

#include "config.h"
#include "position.h"

typedef struct {
    Position position;
} SnakeSegment;

typedef struct {
    SnakeSegment segments[MAX_SNAKE_LENGTH];
    int length;
} Snake;

void snake_init(Snake *snake);
bool snake_check_collision(const Snake *snake, Position position);

#endif
