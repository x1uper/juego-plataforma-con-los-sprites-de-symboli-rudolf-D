#ifndef PLAYER_H
#define PLAYER_H

#include "gba.h"

typedef enum {
    ANIM_IDLE = 0,
    ANIM_RUN,
    ANIM_JUMP,
    ANIM_FALL,
    ANIM_DIE
} AnimState;

typedef struct {
    s16 x, y;
    s16 vx, vy;
    u8  on_ground;
    u8  facing;      // 0 = right, 1 = left
    u8  anim_frame;
    u8  anim_timer;
    AnimState state;
    u8  dead;
} Player;

void player_init(Player *p);
void player_update(Player *p);
void player_draw(Player *p);

#endif
