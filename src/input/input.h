#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>

typedef enum {
    INPUT_DIRECTION_NONE,
    INPUT_DIRECTION_UP,
    INPUT_DIRECTION_DOWN,
    INPUT_DIRECTION_LEFT,
    INPUT_DIRECTION_RIGHT
} InputDirection;

typedef struct {
    InputDirection direction;
    bool restart_pressed;
} InputState;

void input_init(void);
void input_cleanup(void);
InputState input_process(void);

#endif
