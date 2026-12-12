#ifndef HIGHSCORE_H
#define HIGHSCORE_H

typedef struct {
    int score;
} Highscore;

int highscore_load(void);
void highscore_save(int highscore);
int highscore_update(int highscore, int score);

#endif
