#include <stdio.h>

#include "highscore.h"
#include "logger.h"

#define HIGHSCORE_FILE "highscore.txt"

int highscore_load(void)
{
    FILE *file = fopen(HIGHSCORE_FILE, "r");

    if (file == NULL) {
        return 0;
    }

    int highscore = 0;

    if (fscanf(file, "%d", &highscore) != 1 || highscore < 0) {
        logger_error("Failed to read high score.");
        highscore = 0;
    }

    fclose(file);

    return highscore;
}

void highscore_save(int highscore)
{
    FILE *file = fopen(HIGHSCORE_FILE, "w");

    if (file == NULL) {
        logger_error("Failed to open high score file for writing.");
        return;
    }

    if (fprintf(file, "%d\n", highscore) < 0) {
        logger_error("Failed to write high score.");
    }

    fclose(file);
}

int highscore_update(int highscore, int score) {
    if (score <= highscore) {
        return highscore;
    }

    highscore_save(score);

    return score;
}
