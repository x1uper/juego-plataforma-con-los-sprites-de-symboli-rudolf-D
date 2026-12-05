#ifndef SPRITES_DATA_H
#define SPRITES_DATA_H

#include "gba.h"

#define FRAME_W 32
#define FRAME_H 32
#define MAX_FRAMES 7

typedef enum {
    SPR_RUN = 0,
    SPR_IDLE,
    SPR_JUMP,
    SPR_DIE
} SpriteAnim;

void blit_sprite_frame(int x, int y, SpriteAnim anim, int frame, int flip);

#endif
