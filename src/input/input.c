#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#include "input.h"

static struct termios original_terminal;
static int original_flags;

void input_init(void)
{
    struct termios raw;

    tcgetattr(STDIN_FILENO, &original_terminal);

    raw = original_terminal;
    raw.c_lflag &= ~(ICANON | ECHO);

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    original_flags = fcntl(STDIN_FILENO, F_GETFL);
    fcntl(STDIN_FILENO, F_SETFL, original_flags | O_NONBLOCK);
}

void input_cleanup(void)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &original_terminal);
    fcntl(STDIN_FILENO, F_SETFL, original_flags);
}

InputState input_process(void)
{
    InputState input = {0};
    char key;

    while (read(STDIN_FILENO, &key, 1) == 1) {
        switch (key) {
            case 'w':
                input.direction = INPUT_DIRECTION_UP;
                break;

            case 's':
                input.direction = INPUT_DIRECTION_DOWN;
                break;

            case 'a':
                input.direction = INPUT_DIRECTION_LEFT;
                break;

            case 'd':
                input.direction = INPUT_DIRECTION_RIGHT;
                break;
            
            case 'r':
                input.restart_pressed = true;
                break;
        }
    }
    
    return input;
}
