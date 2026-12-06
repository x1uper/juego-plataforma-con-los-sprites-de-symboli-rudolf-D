/* Minimal GBA Platformer - Mode 3 */
#include "gba.h"

int main(void) {
    REG_DISPCNT = MODE_3 | BG2_ENABLE;

    // Sky
    for (int i = 0; i < 240 * 160; i++)
        VRAM[i] = RGB15(10, 16, 28);

    // Ground
    for (int y = 140; y < 160; y++)
        for (int x = 0; x < 240; x++)
            VRAM[y * 240 + x] = RGB15(8, 14, 6);

    int px = 40, py = 120;
    int vy = 0;
    int on_ground = 1;

    while (1) {
        // vsync
        while (REG_VCOUNT >= 160);
        while (REG_VCOUNT < 160);

        // erase old player
        for (int j = -8; j < 20; j++)
            for (int i = 0; i < 16; i++) {
                int x = px + i, y = py + j;
                if (x >= 0 && x < 240 && y >= 0 && y < 140)
                    VRAM[y * 240 + x] = RGB15(10, 16, 28);
            }

        // input
        int vx = 0;
        if (KEY_DOWN_NOW(KEY_LEFT))  vx = -2;
        if (KEY_DOWN_NOW(KEY_RIGHT)) vx = 2;
        if (KEY_DOWN_NOW(KEY_A) && on_ground) {
            vy = -8;
            on_ground = 0;
        }

        // physics
        vy += 1;
        if (vy > 5) vy = 5;
        px += vx;
        py += vy;

        if (px < 0) px = 0;
        if (px > 224) px = 224;

        if (py >= 120) {
            py = 120;
            vy = 0;
            on_ground = 1;
        }

        // draw player (placeholder chibi)
        // body
        for (int j = 0; j < 14; j++)
            for (int i = 2; i < 14; i++)
                VRAM[(py + j) * 240 + (px + i)] = RGB15(28, 18, 10);
        // head
        for (int j = -6; j < 2; j++)
            for (int i = 4; i < 12; i++)
                VRAM[(py + j) * 240 + (px + i)] = RGB15(30, 24, 18);
        // eyes
        VRAM[(py - 3) * 240 + (px + 6)] = 0;
        VRAM[(py - 3) * 240 + (px + 9)] = 0;
    }
    return 0;
}
