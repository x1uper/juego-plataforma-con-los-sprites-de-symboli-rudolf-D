/*
 * Simple GBA Platformer (minimal, self-contained)
 * - Move with D-Pad
 * - Jump with A
 * - Basic gravity + tile collision
 * - Mode 3 bitmap rendering (easy to understand)
 *
 * Compile with devkitARM + libgba
 */

#include <gba.h>
#include <gba_types.h>
#include <gba_video.h>
#include <gba_input.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <gba_sprites.h>

#define SCREEN_W 240
#define SCREEN_H 160
#define PLAYER_W 12
#define PLAYER_H 16
#define TILE     16

#define MAP_W 40
#define MAP_H 12

// Fixed point 8.8
typedef s32 FIXED;
#define FIX(n)     ((FIXED)(n) << 8)
#define UNFIX(n)   ((n) >> 8)

// Physics
#define GRAVITY    0x60
#define JUMP_VEL  -0x480
#define SPEED      0x140

typedef struct {
    FIXED x, y;
    FIXED vx, vy;
    int on_ground;
    int facing;
} Player;

Player player;
int cam_x = 0;

// Simple level (1 = solid)
const u8 level[MAP_H][MAP_W] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
};

// Color helpers for mode 3
static inline u16 rgb(int r, int g, int b) {
    return RGB15(r, g, b);
}

static inline void plot(int x, int y, u16 c) {
    if ((unsigned)x < SCREEN_W && (unsigned)y < SCREEN_H)
        MODE3_FB[y * SCREEN_W + x] = c;
}

static void fill_rect(int x, int y, int w, int h, u16 c) {
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
            plot(x + i, y + j, c);
}

static void hline(int x, int y, int w, u16 c) {
    for (int i = 0; i < w; i++) plot(x + i, y, c);
}

int is_solid(int tx, int ty) {
    if (tx < 0 || ty < 0 || tx >= MAP_W || ty >= MAP_H) return 1;
    return level[ty][tx];
}

void collide(void) {
    int l = UNFIX(player.x);
    int r = l + PLAYER_W - 1;
    int t = UNFIX(player.y);
    int b = t + PLAYER_H - 1;

    player.on_ground = 0;

    // Horizontal
    if (player.vx > 0) {
        int tx = r / TILE;
        if (is_solid(tx, t / TILE) || is_solid(tx, b / TILE)) {
            player.x = FIX(tx * TILE - PLAYER_W);
            player.vx = 0;
        }
    } else if (player.vx < 0) {
        int tx = l / TILE;
        if (is_solid(tx, t / TILE) || is_solid(tx, b / TILE)) {
            player.x = FIX((tx + 1) * TILE);
            player.vx = 0;
        }
    }

    // Recompute after horizontal
    l = UNFIX(player.x);
    r = l + PLAYER_W - 1;
    t = UNFIX(player.y);
    b = t + PLAYER_H - 1;

    // Vertical
    if (player.vy > 0) {
        int ty = b / TILE;
        if (is_solid(l / TILE, ty) || is_solid(r / TILE, ty)) {
            player.y = FIX(ty * TILE - PLAYER_H);
            player.vy = 0;
            player.on_ground = 1;
        }
    } else if (player.vy < 0) {
        int ty = t / TILE;
        if (is_solid(l / TILE, ty) || is_solid(r / TILE, ty)) {
            player.y = FIX((ty + 1) * TILE);
            player.vy = 0;
        }
    }
}

void update_player(void) {
    player.vx = 0;
    if (key_is_down(KEY_LEFT))  { player.vx = -SPEED; player.facing = -1; }
    if (key_is_down(KEY_RIGHT)) { player.vx =  SPEED; player.facing =  1; }
    if (key_hit(KEY_A) && player.on_ground) {
        player.vy = JUMP_VEL;
        player.on_ground = 0;
    }

    player.vy += GRAVITY;
    if (player.vy > 0x600) player.vy = 0x600;

    player.x += player.vx;
    player.y += player.vy;

    collide();

    if (player.x < 0) player.x = 0;
}

void update_camera(void) {
    int px = UNFIX(player.x);
    cam_x = px - SCREEN_W / 2 + PLAYER_W / 2;
    if (cam_x < 0) cam_x = 0;
    int max_cam = MAP_W * TILE - SCREEN_W;
    if (cam_x > max_cam) cam_x = max_cam;
}

void draw(void) {
    // Sky
    for (int y = 0; y < SCREEN_H; y++) {
        u16 c = rgb(8 + y/20, 14 + y/30, 28);
        for (int x = 0; x < SCREEN_W; x++)
            MODE3_FB[y * SCREEN_W + x] = c;
    }

    // Tiles
    for (int ty = 0; ty < MAP_H; ty++) {
        for (int tx = 0; tx < MAP_W; tx++) {
            if (!level[ty][tx]) continue;
            int sx = tx * TILE - cam_x;
            int sy = ty * TILE;
            if (sx < -TILE || sx >= SCREEN_W) continue;

            // Dirt body
            fill_rect(sx, sy + 3, TILE, TILE - 3, rgb(12, 8, 4));
            // Grass top
            fill_rect(sx, sy, TILE, 4, rgb(4, 22, 6));
            hline(sx, sy, TILE, rgb(6, 28, 8));
        }
    }

    // Player (simple placeholder sprite)
    int sx = UNFIX(player.x) - cam_x;
    int sy = UNFIX(player.y);

    // Body (blue jacket)
    fill_rect(sx + 2, sy + 5, 8, 11, rgb(4, 8, 26));
    // Head
    fill_rect(sx + 3, sy, 6, 6, rgb(26, 20, 14));
    // Hair accent
    fill_rect(sx + 2, sy, 8, 2, rgb(18, 10, 4));
    // Eyes
    plot(sx + 4, sy + 2, rgb(0, 0, 0));
    plot(sx + 7, sy + 2, rgb(0, 0, 0));
    // Legs
    fill_rect(sx + 3, sy + 14, 3, 2, rgb(4, 4, 12));
    fill_rect(sx + 7, sy + 14, 3, 2, rgb(4, 4, 12));
}

void init(void) {
    // Mode 3 + BG2
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    player.x = FIX(48);
    player.y = FIX(80);
    player.vx = 0;
    player.vy = 0;
    player.on_ground = 0;
    player.facing = 1;
}

int main(void) {
    irqInit();
    irqEnable(IRQ_VBLANK);

    init();

    while (1) {
        VBlankIntrWait();
        scanKeys();

        update_player();
        update_camera();
        draw();
    }
    return 0;
}
