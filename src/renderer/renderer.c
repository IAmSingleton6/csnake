
#include <stdio.h>

#include "renderer.h"
#include "config.h"
#include "direction.h"

typedef struct {
    bool connected;
    Direction direction;
} SegmentConnection;

static const char *get_segment_character(
    SegmentConnection a,
    SegmentConnection b) {
    if (!a.connected) {
        SegmentConnection temp = a;
        a = b;
        b = temp;
    }

    // No connections
    if (!a.connected) {
        return "#";
    }

    // Single connection: head or tail
    if (!b.connected) {
        switch (a.direction) {
            case DIRECTION_UP:    return "╵";
            case DIRECTION_DOWN:  return "╷";
            case DIRECTION_LEFT:  return "╴";
            case DIRECTION_RIGHT: return "╶";
        }
    }

    // Straight segments
    if ((a.direction == DIRECTION_UP && b.direction == DIRECTION_DOWN) ||
        (a.direction == DIRECTION_DOWN && b.direction == DIRECTION_UP)) {
        return "│";
    }

    if ((a.direction == DIRECTION_LEFT && b.direction == DIRECTION_RIGHT) ||
        (a.direction == DIRECTION_RIGHT && b.direction == DIRECTION_LEFT)) {
        return "─";
    }

    // Corners
    if ((a.direction == DIRECTION_UP && b.direction == DIRECTION_RIGHT) ||
        (a.direction == DIRECTION_RIGHT && b.direction == DIRECTION_UP)) {
        return "└";
    }

    if ((a.direction == DIRECTION_UP && b.direction == DIRECTION_LEFT) ||
        (a.direction == DIRECTION_LEFT && b.direction == DIRECTION_UP)) {
        return "┘";
    }

    if ((a.direction == DIRECTION_DOWN && b.direction == DIRECTION_RIGHT) ||
        (a.direction == DIRECTION_RIGHT && b.direction == DIRECTION_DOWN)) {
        return "┌";
    }

    if ((a.direction == DIRECTION_DOWN && b.direction == DIRECTION_LEFT) ||
        (a.direction == DIRECTION_LEFT && b.direction == DIRECTION_DOWN)) {
        return "┐";
    }

    return "#";
}

static SegmentConnection get_connection_between(
    Position from,
    Position to) {
    if (to.x > from.x) {
        return (SegmentConnection){ true, DIRECTION_RIGHT };
    }

    if (to.x < from.x) {
        return (SegmentConnection){ true, DIRECTION_LEFT };
    }

    if (to.y > from.y) {
        return (SegmentConnection){ true, DIRECTION_DOWN };
    }

    if (to.y < from.y) {
        return (SegmentConnection){ true, DIRECTION_UP };
    }

    return (SegmentConnection){0};
}

static const char *get_snake_segment_character(
    const Snake *snake,
    int index) {
    if (index == 0) {
        switch (snake->direction) {
            case DIRECTION_UP:    return "▲";
            case DIRECTION_DOWN:  return "▼";
            case DIRECTION_LEFT:  return "◀";
            case DIRECTION_RIGHT: return "▶";
        }
    }

    Position current = snake->segments[index].position;

    SegmentConnection a = {0};
    SegmentConnection b = {0};

    // Connection to previous segment
    if (index > 0) {
        a = get_connection_between(current, snake->segments[index - 1].position);
    }

    // Connection to next segment
    if (index < snake->length - 1) {
        b = get_connection_between(current, snake->segments[index + 1].position);
    }

    return get_segment_character(a, b);
}

void renderer_render(const Game *game) {
    printf("\033[H");

    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            Position position = { x, y };
            int snake_index = snake_get_segment_index(&game->snake, position);

            if (snake_index != -1) {
                printf("%s", get_snake_segment_character(&game->snake, snake_index));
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

    printf("Score: %d\r\n", game->score);
    printf("High Score: %d\r\n", game->highscore);
    if (game->state == GAME_OVER) {
        printf("Game Over! Press 'R' to restart or 'Ctrl+C' to exit.\r\n");
    } else {
        printf("Use WASD to control the snake. Press 'R' to restart or Ctrl+C to exit.\r\n");
    }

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
