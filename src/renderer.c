#include <stdio.h>
#include <stdbool.h>

#include "renderer.h"
#include "config.h"

void renderer_render(const Game *game) {
    // Move cursor to top-left corner of terminal
    printf("\033[H");

    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            // TODO: This should be within snake.h as a function
            bool is_snake_part = false;
            for (int i = 0; i < game->snake.length; i++) {
                if (game->snake.segments[i].position.x == x && game->snake.segments[i].position.y == y) {
                    is_snake_part = true;
                    break;
                }
            }

            if (is_snake_part) {
                // TODO: Print direction based on linkage
                printf("#");
            } else if (game->food.position.x == x && game->food.position.y == y) {
                printf("o");
            } else if (x == 0 || x == GRID_WIDTH - 1 || y == 0 || y == GRID_HEIGHT - 1) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("\r\n");
    }

    // Flush the output to ensure it appears immediately
    fflush(stdout);
}

void renderer_init(void) {
    printf("\033[?1049h"); // Enter alternate screen
    printf("\033[?25l");   // Hide cursor
    printf("\033[2J");     // Clear screen
    printf("\033[H");      // Move to top-left
    fflush(stdout);
}

void renderer_cleanup(void) {
    printf("\033[?25h");   // Show cursor
    printf("\033[?1049l"); // Restore original screen
    fflush(stdout);
}
