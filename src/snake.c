#include "snake.h"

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

    return is_opposite_direction(new_direction, current_direction)
        ? current_direction
        : new_direction;
}

static Position move_position(Position position, Direction direction) {
    switch (direction) {
        case DIRECTION_UP:
            position.y--;
            break;

        case DIRECTION_DOWN:
            position.y++;
            break;

        case DIRECTION_LEFT:
            position.x--;
            break;

        case DIRECTION_RIGHT:
            position.x++;
            break;
    }

    return position;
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

void snake_move(Snake *snake, SnakeMovement movement, bool grow) {
    int last_segment = grow ? snake->length : snake->length - 1;

    for (int i = last_segment; i > 0; i--) {
        snake->segments[i].position = snake->segments[i - 1].position;
    }

    snake->segments[0].position = movement.head_position;
    snake->direction = movement.direction;

    if (grow) {
        snake->length++;
    }
}

int snake_get_segment_index(const Snake *snake, Position position) {
    for (int i = 0; i < snake->length; i++) {
        if (position_equal(snake->segments[i].position, position)) {
            return i;
        }
    }

    return -1;
}

SnakeMovement snake_get_next_movement(
    const Snake *snake,
    InputDirection input_direction)
{
    Direction next_direction = input_direction_to_snake_direction(
        input_direction,
        snake->direction
    );

    Position next_head_position = move_position(
        snake->segments[0].position,
        next_direction
    );

    return (SnakeMovement) {
        .direction = next_direction,
        .head_position = next_head_position
    };
}

bool snake_occupies_position(const Snake *snake, Position position) {
    for (int i = 0; i < snake->length; i++) {
        if (snake->segments[i].position.x == position.x &&
            snake->segments[i].position.y == position.y) {
            return true;
        }
    }
    return false;
}

bool snake_would_collide_with_self(const Snake *snake, Position position, bool grow) {
    int segments_to_check = grow
        ? snake->length
        : snake->length - 1;

    for (int i = 0; i < segments_to_check; i++) {
        if (position_equal(snake->segments[i].position, position)) {
            return true;
        }
    }

    return false;
}
