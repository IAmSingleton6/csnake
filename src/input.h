#ifndef INPUT_H
#define INPUT_H

typedef enum {
    DIRECTION_NONE,
    DIRECTION_UP,
    DIRECTION_DOWN,
    DIRECTION_LEFT,
    DIRECTION_RIGHT
} Direction;

typedef struct {
    Direction direction;
} InputState;

void input_init(void);
void input_cleanup(void);
InputState input_process(void);

#endif
