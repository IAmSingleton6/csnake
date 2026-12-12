#include "snake.h"
#include "config.h"

void snake_init(Snake *snake) {
    snake->length = INITIAL_SNAKE_LENGTH;
    for (int i = 0; i < snake->length; i++) {
        snake->segments[i].position.x = GRID_WIDTH / 2 - i;
        snake->segments[i].position.y = GRID_HEIGHT / 2;
    }
}
