#include "player.h"
#include "level.h"

#define GRAVITY      1
#define JUMP_FORCE  -8
#define MOVE_SPEED   2
#define MAX_FALL    6

void player_init(Player *p) {
    p->x = 40;
    p->y = 100;
    p->vx = 0;
    p->vy = 0;
    p->on_ground = 0;
    p->facing = 0;
    p->anim_frame = 0;
}

void player_update(Player *p) {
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
    }
    
    // Apply gravity
    p->vy += GRAVITY;
    if(p->vy > MAX_FALL) p->vy = MAX_FALL;
    
    // Move X
    p->x += p->vx;
    
    // Simple bounds
    if(p->x < 0) p->x = 0;
    if(p->x > SCREEN_WIDTH - 16) p->x = SCREEN_WIDTH - 16;
    
    // Move Y + collision with ground
    p->y += p->vy;
    
    // Ground collision (simple floor at y=120)
    if(p->y >= 120) {
        p->y = 120;
        p->vy = 0;
        p->on_ground = 1;
    } else {
        p->on_ground = 0;
    }
    
    // Platform collisions (very simple)
    // Check against level platforms
    for(int i = 0; i < LEVEL_NUM_PLATFORMS; i++) {
        Platform *plat = &level_platforms[i];
        if(p->vy >= 0 && // falling
           p->x + 12 > plat->x && p->x < plat->x + plat->w &&
           p->y + 16 >= plat->y && p->y + 16 <= plat->y + 4) {
            p->y = plat->y - 16;
            p->vy = 0;
            p->on_ground = 1;
        }
    }
    
    // Animation
    if(p->vx != 0) {
        p->anim_frame++;
    } else {
        p->anim_frame = 0;
    }
}

void player_draw(Player *p) {
    // Simple 16x16 rectangle as player (placeholder for sprite)
    // Body
    u16 color = RGB15(31, 20, 10); // brownish (horse girl vibe)
    draw_rect(p->x, p->y, 12, 14, color);
    
    // Head
    draw_rect(p->x + 2, p->y - 6, 8, 8, RGB15(31, 26, 20));
    
    // Eyes
    plot(p->x + 4, p->y - 3, RGB15(0,0,0));
    plot(p->x + 7, p->y - 3, RGB15(0,0,0));
    
    // Simple legs indication
    if((p->anim_frame / 4) % 2 == 0) {
        draw_rect(p->x + 2, p->y + 14, 3, 4, RGB15(10,10,20));
        draw_rect(p->x + 7, p->y + 14, 3, 4, RGB15(10,10,20));
    } else {
        draw_rect(p->x + 1, p->y + 14, 3, 4, RGB15(10,10,20));
        draw_rect(p->x + 8, p->y + 14, 3, 4, RGB15(10,10,20));
    }
}
