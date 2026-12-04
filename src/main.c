/*
 * Simple GBA Platformer
 * Controls: D-Pad move, A = jump
 * Bare-metal style for easy compilation
 */

#include "gba.h"
#include "player.h"
#include "level.h"

// Simple double buffer
u16 *vid_page = (u16*)0x06000000;

void vsync(void) {
    while(REG_VCOUNT >= 160);
    while(REG_VCOUNT < 160);
}

void init_gba(void) {
    // Mode 3 (240x160 16bpp) for simplicity - easy to draw pixels
    REG_DISPCNT = MODE_3 | BG2_ENABLE;
}

int main(void) {
    init_gba();
    
    Player player;
    player_init(&player);
    
    // Clear screen to sky blue
    for(int i = 0; i < 240*160; i++) {
        vid_page[i] = RGB15(12, 18, 28);
    }
    
    // Main loop
    while(1) {
        vsync();
        
        // Clear previous frame roughly (simple)
        // In a real game we'd use tiles/sprites
        
        player_update(&player);
        level_draw();
        player_draw(&player);
        
        // Simple HUD text using pixels would go here
    }
    
    return 0;
}
