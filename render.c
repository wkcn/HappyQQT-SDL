#include "game.h"
#include "render.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

uint8_t framebuffer[SCREEN_H][SCREEN_W];
uint32_t palette[256];

void init_palette(void) {
    // Reproduce the VGA DAC programming from color.asm
    // The original programs colors 255 down to 1 (cl loops from 255 to 1)
    // For color index N:
    //   R (6-bit) = (N >> 2) & 0x38
    //   G (6-bit) = (N << 1) & 0x38
    //   B (6-bit) = (N << 4) & 0x30
    // VGA DAC uses 6-bit values (0-63), scale to 8-bit
    for (int i = 0; i < 256; i++) {
        uint8_t r6 = (i >> 2) & 0x38;
        uint8_t g6 = (i << 1) & 0x38;
        uint8_t b6 = (i << 4) & 0x30;
        // Scale 6-bit VGA DAC to 8-bit: multiply by 255/63 ~ *4.048
        // The max values are 0x38=56 for R/G and 0x30=48 for B
        uint8_t r = (r6 * 255) / 63;
        uint8_t g = (g6 * 255) / 63;
        uint8_t b = (b6 * 255) / 63;
        palette[i] = (0xFF << 24) | (r << 16) | (g << 8) | b;
    }
    // Color 0 is black (the loop skips 0, but default VGA DAC for 0 is black)
    palette[0] = 0xFF000000;
}

void draw_sprite(uint8_t *data, int offset, int cx, int cy, int w, int h) {
    uint8_t *src = data + offset;
    for (int row = 0; row < h; row++) {
        int sy = cy + row;
        if (sy < 0 || sy >= SCREEN_H) {
            src += w;
            continue;
        }
        for (int col = 0; col < w; col++) {
            int sx = cx + col;
            uint8_t pixel = *src++;
            if (pixel == TRANSPARENT_COLOR) continue;
            if (sx < 0 || sx >= SCREEN_W) continue;
            framebuffer[sy][sx] = pixel;
        }
    }
}

void clear_framebuffer(void) {
    memset(framebuffer, 0, sizeof(framebuffer));
}

uint8_t *load_resource(const char *filename, int expected_size) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Failed to open resource: %s\n", filename);
        return NULL;
    }
    uint8_t *data = malloc(expected_size);
    if (!data) {
        fclose(f);
        return NULL;
    }
    int read = fread(data, 1, expected_size, f);
    fclose(f);
    if (read != expected_size) {
        fprintf(stderr, "Resource %s: expected %d bytes, got %d\n", filename, expected_size, read);
        free(data);
        return NULL;
    }
    return data;
}

int load_all_resources(const char *res_dir) {
    char path[512];

#define LOAD_RES(var, name, size) do { \
    snprintf(path, sizeof(path), "%s/%s", res_dir, name); \
    var = load_resource(path, size); \
    if (!var) return -1; \
} while(0)

    LOAD_RES(res_mappic,   "mappic.res",   32768);
    LOAD_RES(res_huoying,  "huoying.res",  25600);
    LOAD_RES(res_boss,     "boss.res",     25600);
    LOAD_RES(res_football, "football.res",  1296);
    LOAD_RES(res_people,   "people.res",    4096);
    LOAD_RES(res_power,    "power.res",     2304);
    LOAD_RES(res_win,      "win.res",       2450);
    LOAD_RES(res_lose,     "lose.res",      2450);
    LOAD_RES(res_title,    "title.res",    64000);

#undef LOAD_RES
    return 0;
}

void free_all_resources(void) {
    free(res_mappic);
    free(res_huoying);
    free(res_boss);
    free(res_football);
    free(res_people);
    free(res_power);
    free(res_win);
    free(res_lose);
    free(res_title);
}
