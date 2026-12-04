#ifndef LEVEL_H
#define LEVEL_H

#include "gba.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} Platform;

#define LEVEL_NUM_PLATFORMS 5

extern Platform level_platforms[LEVEL_NUM_PLATFORMS];

void level_draw(void);

#endif
