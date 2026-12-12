#include <stdlib.h>
#include <stdbool.h>

#include "food.h"
#include "logger.h"

void food_init(Food *food, const Snake *snake) {
    food_place_random(food, snake);
}

void food_place_random(Food *food, const Snake *snake) {
    Position available[GRID_WIDTH * GRID_HEIGHT];
    int count = 0;

    for (int y = 1; y < GRID_HEIGHT - 1; y++) {
        for (int x = 1; x < GRID_WIDTH - 1; x++) {
            // TODO: This should be within snake.h as a function
            bool isOccupied = false;
            for (int i = 0; i < snake->length; i++) {
                if (snake->segments[i].position.x == x && snake->segments[i].position.y == y) {
                    isOccupied = true;
                    break;
                }
            }

            if (!isOccupied) {
                available[count++] = (Position){ x, y };
            }
        }
    }

    if (count == 0) {
        logger_error("No available positions to place food.");
        return;
    }

    int randomIndex = rand() % count;
    food->position = available[randomIndex];
}
