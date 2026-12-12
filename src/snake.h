#ifndef SNAKE_H
#define SNAKE_H

#include <stdbool.h>

#include "config.h"
#include "types.h"
#include "input.h"

typedef struct {
    Position position;
} SnakeSegment;

typedef struct {
    SnakeSegment segments[MAX_SNAKE_LENGTH];
    int length;
    Direction direction;
} Snake;

void snake_init(Snake *snake);
void snake_process(Snake *snake, InputDirection inputDirection, bool grow);
bool snake_check_collision(const Snake *snake, Position position);

#endif
