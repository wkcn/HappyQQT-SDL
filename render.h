#ifndef RENDER_H
#define RENDER_H

#include <stdint.h>

// Framebuffer (indexed color, 320x200)
extern uint8_t framebuffer[SCREEN_H][SCREEN_W];

// Palette (256 entries, RGBA)
extern uint32_t palette[256];

void init_palette(void);
void draw_sprite(uint8_t *data, int offset, int cx, int cy, int w, int h);
void clear_framebuffer(void);

// Resource loading
uint8_t *load_resource(const char *filename, int expected_size);
int load_all_resources(const char *res_dir);
void free_all_resources(void);

#endif
