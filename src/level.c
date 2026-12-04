#include "level.h"

Platform level_platforms[LEVEL_NUM_PLATFORMS] = {
    {  30, 110, 60, 8 },
    { 110,  90, 50, 8 },
    { 180,  70, 40, 8 },
    {  60,  55, 45, 8 },
    { 140,  40, 55, 8 },
};

void level_draw(void) {
    // Ground
    draw_rect(0, 136, SCREEN_WIDTH, 24, RGB15(8, 16, 6));  // grass
    draw_rect(0, 144, SCREEN_WIDTH, 16, RGB15(12, 8, 4));   // dirt
    
    // Platforms
    for(int i = 0; i < LEVEL_NUM_PLATFORMS; i++) {
        Platform *p = &level_platforms[i];
        // Top grass
        draw_rect(p->x, p->y, p->w, 3, RGB15(10, 20, 8));
        // Body
        draw_rect(p->x, p->y + 3, p->w, p->h - 3, RGB15(14, 10, 6));
    }
    
    // Simple decorative elements (coins / flags later)
    // Flag pole at the end
    draw_rect(220, 20, 3, 116, RGB15(20, 20, 20));
    draw_rect(223, 20, 12, 8, RGB15(31, 5, 5)); // red flag
}
