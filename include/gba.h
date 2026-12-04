#ifndef GBA_H
#define GBA_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef signed short   s16;
typedef signed int     s32;

#define REG_BASE        0x04000000
#define REG_DISPCNT     *(volatile u16*)(REG_BASE + 0x00)
#define REG_VCOUNT      *(volatile u16*)(REG_BASE + 0x06)
#define REG_KEYINPUT    *(volatile u16*)(REG_BASE + 0x130)

#define MODE_3          0x0003
#define BG2_ENABLE      0x0400

#define KEY_A           0x0001
#define KEY_B           0x0002
#define KEY_SELECT      0x0004
#define KEY_START       0x0008
#define KEY_RIGHT       0x0010
#define KEY_LEFT        0x0020
#define KEY_UP          0x0040
#define KEY_DOWN        0x0080
#define KEY_R           0x0100
#define KEY_L           0x0200

#define KEY_MASK        0x03FF

// Key helpers
#define KEY_DOWN_NOW(key)  (~(REG_KEYINPUT) & key)

// RGB15 macro
#define RGB15(r,g,b)  ((r) | ((g)<<5) | ((b)<<10))

// Video
#define VRAM            ((u16*)0x06000000)
#define SCREEN_WIDTH    240
#define SCREEN_HEIGHT   160

static inline void plot(int x, int y, u16 color) {
    if(x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT)
        VRAM[y * SCREEN_WIDTH + x] = color;
}

static inline void draw_rect(int x, int y, int w, int h, u16 color) {
    for(int j = 0; j < h; j++)
        for(int i = 0; i < w; i++)
            plot(x + i, y + j, color);
}

#endif
