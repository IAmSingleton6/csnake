#ifndef RENDERER_H
#define RENDERER_H

#include "game.h"

void renderer_render(const Game *game);
void renderer_init(void);
void renderer_cleanup(void);

#endif