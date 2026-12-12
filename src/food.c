#include <stdlib.h>

#include "food.h"
#include "logger.h"

static Position available[GRID_WIDTH * GRID_HEIGHT];

void food_init(Food *food, const Snake *snake) {
    *food = (Food) {0};
    food_place_random(food, snake);
}

void food_place_random(Food *food, const Snake *snake) {
    int available_count = 0;

    for (int y = 1; y < GRID_HEIGHT - 1; y++) {
        for (int x = 1; x < GRID_WIDTH - 1; x++) {
            Position pos = { x, y };
            if (!snake_occupies_position(snake, pos)) {
                available[available_count++] = pos;
            }
        }
    }

    if (available_count == 0) {
        logger_error("No available positions to place food.");
        return;
    }

    int randomIndex = rand() % available_count;
    food->position = available[randomIndex];
}
