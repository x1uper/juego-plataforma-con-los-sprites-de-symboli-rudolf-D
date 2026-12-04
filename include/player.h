#ifndef PLAYER_H
#define PLAYER_H

#include "gba.h"

typedef struct {
    s16 x, y;       // position
    s16 vx, vy;     // velocity
    u8  on_ground;
    u8  facing;     // 0 = right, 1 = left
    u8  anim_frame;
} Player;

void player_init(Player *p);
void player_update(Player *p);
void player_draw(Player *p);

#endif
