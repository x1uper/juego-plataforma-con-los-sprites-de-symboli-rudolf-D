#include "player.h"
#include "level.h"

#define GRAVITY      1
#define JUMP_FORCE  -9
#define MOVE_SPEED   2
#define MAX_FALL     6

void player_init(Player *p) {
    p->x = 40;
    p->y = 100;
    p->vx = 0;
    p->vy = 0;
    p->on_ground = 0;
    p->facing = 0;
    p->anim_frame = 0;
    p->anim_timer = 0;
    p->state = ANIM_IDLE;
    p->dead = 0;
}

void player_update(Player *p) {
    if(p->dead) {
        p->state = ANIM_DIE;
        p->anim_timer++;
        if(p->anim_timer > 4) {
            p->anim_timer = 0;
            if(p->anim_frame < 6) p->anim_frame++;
        }
        return;
    }

    // Input
    p->vx = 0;
    if(KEY_DOWN_NOW(KEY_LEFT)) {
        p->vx = -MOVE_SPEED;
        p->facing = 1;
    }
    if(KEY_DOWN_NOW(KEY_RIGHT)) {
        p->vx = MOVE_SPEED;
        p->facing = 0;
    }
    
    // Jump
    if(KEY_DOWN_NOW(KEY_A) && p->on_ground) {
        p->vy = JUMP_FORCE;
        p->on_ground = 0;
        p->state = ANIM_JUMP;
    }
    
    // Apply gravity
    p->vy += GRAVITY;
    if(p->vy > MAX_FALL) p->vy = MAX_FALL;
    
    // Move X
    p->x += p->vx;
    if(p->x < 0) p->x = 0;
    if(p->x > SCREEN_WIDTH - 32) p->x = SCREEN_WIDTH - 32;
    
    // Move Y
    p->y += p->vy;
    
    // Ground collision
    if(p->y >= 120) {
        p->y = 120;
        p->vy = 0;
        p->on_ground = 1;
    } else {
        p->on_ground = 0;
    }
    
    // Platform collisions
    for(int i = 0; i < LEVEL_NUM_PLATFORMS; i++) {
        Platform *plat = &level_platforms[i];
        if(p->vy >= 0 &&
           p->x + 24 > plat->x && p->x + 8 < plat->x + plat->w &&
           p->y + 32 >= plat->y && p->y + 32 <= plat->y + 6) {
            p->y = plat->y - 32;
            p->vy = 0;
            p->on_ground = 1;
        }
    }
    
    // Animation state machine
    if(!p->on_ground) {
        if(p->vy < 0) p->state = ANIM_JUMP;
        else p->state = ANIM_FALL;
    } else if(p->vx != 0) {
        p->state = ANIM_RUN;
    } else {
        p->state = ANIM_IDLE;
    }
    
    // Advance frames
    p->anim_timer++;
    int speed = (p->state == ANIM_RUN) ? 3 : 6;
    if(p->anim_timer >= speed) {
        p->anim_timer = 0;
        p->anim_frame++;
        
        // Loop lengths (approximate, adjust after seeing the sheet)
        if(p->state == ANIM_RUN && p->anim_frame > 6) p->anim_frame = 0;
        if(p->state == ANIM_IDLE && p->anim_frame > 3) p->anim_frame = 0;
        if(p->state == ANIM_JUMP || p->state == ANIM_FALL) p->anim_frame = 0;
    }
}

void player_draw(Player *p) {
    // Placeholder until full sprite data is integrated
    // Body color changes slightly by state
    u16 body = RGB15(31, 20, 10);
    if(p->state == ANIM_DIE) body = RGB15(20, 8, 8);
    
    // Simple chibi body (will be replaced by blit_frame)
    draw_rect(p->x + 8, p->y + 8, 16, 20, body);
    draw_rect(p->x + 10, p->y, 12, 12, RGB15(31, 26, 20)); // head
    
    // Eyes
    if(p->state != ANIM_DIE) {
        plot(p->x + 13, p->y + 4, RGB15(0,0,0));
        plot(p->x + 18, p->y + 4, RGB15(0,0,0));
    }
    
    // Legs animation
    if(p->state == ANIM_RUN) {
        int offset = (p->anim_frame % 2) ? 2 : -2;
        draw_rect(p->x + 10 + offset, p->y + 28, 4, 6, RGB15(10,10,20));
        draw_rect(p->x + 18 - offset, p->y + 28, 4, 6, RGB15(10,10,20));
    } else {
        draw_rect(p->x + 12, p->y + 28, 4, 6, RGB15(10,10,20));
        draw_rect(p->x + 18, p->y + 28, 4, 6, RGB15(10,10,20));
    }
}
