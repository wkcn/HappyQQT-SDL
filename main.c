#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "render.h"

#define WINDOW_SCALE 3
#define FPS 60
#define FRAME_DELAY (1000 / FPS)

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static uint32_t rgba_buffer[SCREEN_H][SCREEN_W];

static void framebuffer_to_rgba(void) {
    for (int y = 0; y < SCREEN_H; y++) {
        for (int x = 0; x < SCREEN_W; x++) {
            rgba_buffer[y][x] = palette[framebuffer[y][x]];
        }
    }
}

static void present_screen(void) {
    framebuffer_to_rgba();
    SDL_UpdateTexture(texture, NULL, rgba_buffer, SCREEN_W * sizeof(uint32_t));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
}

// Drawing helpers that mirror the ASM routines

static void draw_map_layer(const uint8_t map[WIN_ROW + 1][WIN_COL], uint8_t *tileset) {
    for (int row = 0; row < WIN_ROW + 1; row++) {
        for (int col = 0; col < WIN_COL; col++) {
            uint8_t tile = map[row][col];
            if (tile == 0) continue;
            int offset = (tile - 1) * GRID_WIDTH * GRID_WIDTH;
            draw_sprite(tileset, offset, col * GRID_WIDTH, row * GRID_WIDTH, GRID_WIDTH, GRID_WIDTH);
        }
    }
}

static void draw_map(void) {
    draw_map_layer(map0_data, res_mappic);
    draw_map_layer(map3_data, res_people);
}

static void draw_hp(void) {
    // Bottom 8 rows: background color
    for (int y = 192; y < 200; y++) {
        for (int x = 0; x < 320; x++) {
            framebuffer[y][x] = 0x01; // dark blue
        }
    }

    // HP bar (top 4 rows to avoid flicker, as in original)
    int hp_width = (320 / BOSS_MAX_HP) * boss_hp;
    for (int row = 0; row < 4; row++) {
        for (int x = 0; x < 320; x++) {
            if (x < hp_width) {
                framebuffer[row][x] = 0xE0; // red (11100000b)
            } else {
                framebuffer[row][x] = 0x20; // green (00100000b)
            }
        }
    }
}

static void draw_player(Player *p) {
    int frame_offset = p->pat * PLAYER_W * PLAYER_H;
    int dir_offset = p->dir * PLAYER_W * PLAYER_H * 4;
    int offset = dir_offset + frame_offset;

    int cx = (p->x >> 4) + (GRID_WIDTH - PLAYER_W) / 2;
    int cy = (p->y >> 4) + (GRID_WIDTH - PLAYER_H);

    draw_sprite(p->graph, offset, cx, cy, PLAYER_W, PLAYER_H);
}

static void draw_bomb_sprite(Bomb *b) {
    int offset = b->pat * BOMB_SPRITE_SIZE * BOMB_SPRITE_SIZE;
    int cx = (b->x >> 4) + (GRID_WIDTH - BOMB_SPRITE_SIZE) / 2;
    int cy = (b->y >> 4) + (GRID_WIDTH - BOMB_SPRITE_SIZE);
    draw_sprite(b->graph, offset, cx, cy, BOMB_SPRITE_SIZE, BOMB_SPRITE_SIZE);
}

static void draw_power_effect(PowerEffect *p) {
    int offset = p->pat * GRID_WIDTH * GRID_WIDTH;
    int cx = p->x >> 4;
    int cy = p->y >> 4;
    draw_sprite(res_power, offset, cx, cy, GRID_WIDTH, GRID_WIDTH);
}

typedef enum {
    STATE_TITLE,
    STATE_PLAYING,
    STATE_GAMEOVER
} GameState;

static int find_res_dir(char *out, int out_size, const char *argv0) {
    // Try relative to executable: ./res/
    // Try current directory: ./res/
    const char *candidates[] = {
        "./res",
    };
    for (int i = 0; i < 3; i++) {
        char path[512];
        snprintf(path, sizeof(path), "%s/mappic.res", candidates[i]);
        FILE *f = fopen(path, "rb");
        if (f) {
            fclose(f);
            snprintf(out, out_size, "%s", candidates[i]);
            return 0;
        }
    }
    // Try based on argv0
    if (argv0) {
        char dir[512];
        strncpy(dir, argv0, sizeof(dir) - 1);
        dir[sizeof(dir) - 1] = 0;
        char *slash = strrchr(dir, '/');
        if (slash) {
            *slash = 0;
            char path[512];
            snprintf(path, sizeof(path), "%s/res/mappic.res", dir);
            FILE *f = fopen(path, "rb");
            if (f) {
                fclose(f);
                snprintf(out, out_size, "%s/res", dir);
                return 0;
            }
        }
    }
    return -1;
}

int main(int argc, char *argv[]) {
    (void)argc;

    // Find resource directory
    char res_dir[512];
    if (find_res_dir(res_dir, sizeof(res_dir), argv[0]) != 0) {
        fprintf(stderr, "Cannot find resource directory (res/*.res files)\n");
        return 1;
    }
    printf("Using resources from: %s\n", res_dir);

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("HappyQQT",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_W * WINDOW_SCALE, SCREEN_H * WINDOW_SCALE,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    }
    SDL_RenderSetLogicalSize(renderer, SCREEN_W, SCREEN_H);
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0"); // nearest neighbor

    texture = SDL_CreateTexture(renderer,
        SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
        SCREEN_W, SCREEN_H);

    init_palette();

    if (load_all_resources(res_dir) != 0) {
        fprintf(stderr, "Failed to load resources\n");
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    game_srand();

    GameState state = STATE_TITLE;
    int running = 1;

    while (running) {
        Uint32 frame_start = SDL_GetTicks();
        SDL_Event event;

        switch (state) {
        case STATE_TITLE:
            // Draw title screen
            clear_framebuffer();
            draw_sprite(res_title, 0, 0, 0, SCREEN_W, SCREEN_H);
            present_screen();

            // Wait for any key
            while (running) {
                while (SDL_PollEvent(&event)) {
                    if (event.type == SDL_QUIT) { running = 0; break; }
                    if (event.type == SDL_KEYDOWN) {
                        start_game();
                        state = STATE_PLAYING;
                        goto next_frame;
                    }
                }
                if (!running) break;
                SDL_Delay(16);
            }
            break;

        case STATE_PLAYING: {
            // Process input
            key_pressed = 0;
            key_available = 0;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT) { running = 0; break; }
                if (event.type == SDL_KEYDOWN) {
                    switch (event.key.keysym.sym) {
                        case SDLK_UP:    key_pressed = 0x4800; key_available = 1; break;
                        case SDLK_DOWN:  key_pressed = 0x5000; key_available = 1; break;
                        case SDLK_LEFT:  key_pressed = 0x4B00; key_available = 1; break;
                        case SDLK_RIGHT: key_pressed = 0x4D00; key_available = 1; break;
                        case SDLK_SPACE: key_pressed = 0x3920; key_available = 1; break;
                        case SDLK_ESCAPE: running = 0; break;
                    }
                }
            }
            if (!running) break;

            // === Game tick (mirrors WKCNINTTimer ISR) ===
            game_update();
            draw_map();
            draw_hp();
            update_football();

            // Update/draw bombs
            for (int i = 0; i < TOTAL_BOMB; i++) {
                if (!bombs[i].used) continue;
                update_bomb(&bombs[i]);
                if (bombs[i].used) {
                    draw_bomb_sprite(&bombs[i]);
                }
            }

            // Player
            if (player_hp > 0) {
                // Key input (mirrors KeyJudge)
                if (key_available) {
                    Player *p = &players[0];
                    // Only process if at target
                    if (p->x == p->tx && p->y == p->ty) {
                        int cx = (p->x + 0x80) >> 8;
                        int cy = (p->y + 0x80) >> 8;

                        if (key_pressed == 0x4800) { // UP
                            p->dir = 3;
                            int ncy = cy - 1;
                            tq_kick(0, -1, cx, ncy);
                            if (is_passed_player(cx, ncy)) {
                                p->ty -= PLAYER_VV;
                            } else {
                                p->ty = (p->ty + 0x80) & 0xFF00;
                            }
                        } else if (key_pressed == 0x5000) { // DOWN
                            p->dir = 0;
                            int ncy = cy + 1;
                            tq_kick(0, 1, cx, ncy);
                            if (is_passed_player(cx, ncy)) {
                                p->ty += PLAYER_VV;
                            } else {
                                p->ty = (p->ty + 0x80) & 0xFF00;
                            }
                        } else if (key_pressed == 0x4B00) { // LEFT
                            p->dir = 1;
                            int ncx = cx - 1;
                            tq_kick(-1, 0, ncx, cy);
                            if (is_passed_player(ncx, cy)) {
                                p->tx -= PLAYER_VV;
                            } else {
                                p->tx = (p->tx + 0x80) & 0xFF00;
                            }
                        } else if (key_pressed == 0x4D00) { // RIGHT
                            p->dir = 2;
                            int ncx = cx + 1;
                            tq_kick(1, 0, ncx, cy);
                            if (is_passed_player(ncx, cy)) {
                                p->tx += PLAYER_VV;
                            } else {
                                p->tx = (p->tx + 0x80) & 0xFF00;
                            }
                        }
                    }
                }
                update_player(&players[0]);
                draw_player(&players[0]);
            }

            // Boss
            update_boss();
            if (boss_hp > 0) {
                draw_player(&players[1]);
            }

            // Power effects: update and draw together (original draws even
            // on the frame count reaches 0, before marking unused)
            for (int i = 0; i < TOTAL_POWER; i++) {
                if (!powers[i].used) continue;
                powers[i].count--;
                if (powers[i].count == 0) {
                    int px = powers[i].x >> 8;
                    int py = powers[i].y >> 8;
                    if ((unsigned)px < WIN_COL && (unsigned)py < WIN_ROW)
                        state_data[py][px] = 0;
                    powers[i].used = 0;
                }
                // Draw even if just freed (matching original)
                draw_power_effect(&powers[i]);
            }

            // Win/Lose check
            if (player_hp == 0) {
                draw_sprite(res_lose, 0, 30, 30, 70, 35);
                is_start_game = 0;
                state = STATE_GAMEOVER;
            } else if (boss_hp == 0) {
                draw_sprite(res_win, 0, 30, 30, 70, 35);
                is_start_game = 0;
                state = STATE_GAMEOVER;
            }

            present_screen();
            break;
        }

        case STATE_GAMEOVER:
            // Keep showing last frame, wait for spacebar
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT) { running = 0; break; }
                if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_SPACE) {
                    state = STATE_TITLE;
                    break;
                }
            }
            SDL_Delay(16);
            break;
        }

next_frame:;
        Uint32 frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frame_time);
        }
    }

    free_all_resources();
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
