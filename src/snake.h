#ifndef SNAKE_H
#define SNAKE_H

#include <stdbool.h>

#include "config.h"
#include "position.h"
#include "input.h"

typedef struct {
    Position position;
} SnakeSegment;

typedef struct {
    SnakeSegment segments[MAX_SNAKE_LENGTH];
    int length;
    Direction direction;
} Snake;

typedef struct {
    Position head_position;
    Direction direction;
} SnakeMovement;

void snake_init(Snake *snake);
void snake_move(Snake *snake, SnakeMovement movement, bool grow);
int snake_get_segment_index(const Snake *snake, Position position);
SnakeMovement snake_get_next_movement(const Snake *snake, InputDirection input_direction);
bool snake_would_collide_with_self(const Snake *snake, Position position, bool grow);
bool snake_occupies_position(const Snake *snake, Position position);

#endif
