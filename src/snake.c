#include "snake.h"
#include "config.h"

static bool is_opposite_direction(Direction direction_a, Direction direction_b) {
    return (direction_a == DIRECTION_UP && direction_b == DIRECTION_DOWN) ||
           (direction_a == DIRECTION_DOWN && direction_b == DIRECTION_UP) ||
           (direction_a == DIRECTION_LEFT && direction_b == DIRECTION_RIGHT) ||
           (direction_a == DIRECTION_RIGHT && direction_b == DIRECTION_LEFT);
}

static Direction input_direction_to_snake_direction(
    InputDirection input_direction,
    Direction current_direction)
{
    Direction new_direction;

    switch (input_direction) {
        case INPUT_DIRECTION_UP:
            new_direction = DIRECTION_UP;
            break;

        case INPUT_DIRECTION_DOWN:
            new_direction = DIRECTION_DOWN;
            break;

        case INPUT_DIRECTION_LEFT:
            new_direction = DIRECTION_LEFT;
            break;

        case INPUT_DIRECTION_RIGHT:
            new_direction = DIRECTION_RIGHT;
            break;

        case INPUT_DIRECTION_NONE:
        default:
            return current_direction;
    }

    if (is_opposite_direction(new_direction, current_direction)) {
        return current_direction;
    }

    return new_direction;
}

void snake_init(Snake *snake) {
    *snake = (Snake) {
        .length = INITIAL_SNAKE_LENGTH,
        .direction = INITIAL_SNAKE_DIRECTION
    };

    for (int i = 0; i < snake->length; i++) {
        snake->segments[i].position.x = GRID_WIDTH / 2 - i;
        snake->segments[i].position.y = GRID_HEIGHT / 2;
    }
}

void snake_process(Snake *snake, InputDirection inputDirection, bool grow) {
    int last_segment = grow ? snake->length : snake->length - 1;
    for (int i = last_segment; i > 0; i--) {
        snake->segments[i].position = snake->segments[i - 1].position;
    }

    snake->direction = input_direction_to_snake_direction(inputDirection, snake->direction);

    Position *head_position = &snake->segments[0].position;
    switch (snake->direction) {
        case DIRECTION_UP:
            head_position->y--;
            break;

        case DIRECTION_DOWN:
            head_position->y++;
            break;

        case DIRECTION_LEFT:
            head_position->x--;
            break;

        case DIRECTION_RIGHT:
            head_position->x++;
            break;
    }

    if (grow) {
        snake->length++;
    }
}

bool snake_check_collision(const Snake *snake, Position position) {
    for (int i = 0; i < snake->length; i++) {
        if (snake->segments[i].position.x == position.x &&
            snake->segments[i].position.y == position.y) {
            return true;
        }
    }
    return false;
}
