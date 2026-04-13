#include "game.h"
#include "render.h"
#include <string.h>
#include <time.h>

// Game state
Player players[2];
Bomb bombs[TOTAL_BOMB];
PowerEffect powers[TOTAL_POWER];
uint8_t passed_data[WIN_ROW][WIN_COL];
uint8_t state_data[WIN_ROW][WIN_COL];
uint8_t player_hp;
uint8_t boss_hp;
uint16_t player_noharm;
uint16_t boss_noharm;
uint8_t is_start_game;

// Football state
uint16_t football_tc;
uint8_t football_num;
uint8_t football_max_num;
uint16_t football_inc_count;

// Resources
uint8_t *res_mappic;
uint8_t *res_huoying;
uint8_t *res_boss;
uint8_t *res_football;
uint8_t *res_people;
uint8_t *res_power;
uint8_t *res_win;
uint8_t *res_lose;
uint8_t *res_title;

// Input
int key_pressed = 0;
int key_available = 0;

// PRNG
uint16_t rand_seed = 0;

uint16_t game_rand(void) {
    rand_seed = (uint16_t)(rand_seed * 109 + 71);
    return rand_seed;
}

void game_srand(void) {
    rand_seed = (uint16_t)(time(NULL) & 0xFFFF);
}

// Map data from map0.asm
const uint8_t map0_data[WIN_ROW + 1][WIN_COL] = {
    { 1, 2, 3, 4, 5, 4, 5, 4, 5, 6, 7, 8, 7, 8, 7, 8, 7, 8, 67, 68},
    {25, 12, 13, 12, 13, 12, 13, 12, 13, 14, 13, 12, 13, 12, 13, 12, 13, 12, 99, 68},
    {33, 12, 13, 12, 13, 12, 13, 12, 13, 14, 13, 12, 13, 12, 13, 12, 13, 12, 99, 68},
    { 9, 10, 11, 12, 13, 12, 13, 12, 13, 14, 13, 12, 13, 12, 13, 12, 73, 74, 75, 68},
    {17, 18, 19, 12, 13, 12, 13, 20, 21, 22, 23, 24, 13, 12, 13, 12, 81, 82, 83, 68},
    {25, 26, 27, 12, 13, 12, 13, 28, 29, 30, 31, 32, 13, 12, 13, 12, 89, 90, 91, 68},
    {33, 34, 35, 12, 13, 12, 13, 36, 37, 38, 39, 40, 13, 12, 13, 12, 97, 98, 99, 68},
    {41, 42, 43, 12, 13, 12, 13, 44, 45, 46, 47, 48, 13, 12, 13, 12,105,106,107, 68},
    {49, 50, 51, 12, 13, 12, 13, 52, 53, 54, 55, 56, 13, 12, 13, 12,113,114,115, 68},
    {25, 12, 13, 12, 13, 12, 13, 12, 13, 14, 13, 12, 13, 12, 13, 12, 13, 12, 99, 68},
    {33, 12, 13, 12, 13, 12, 13, 12, 13, 14, 13, 12, 13, 12, 13, 12, 13, 12, 99, 68},
    {57, 58, 59, 60, 59, 60, 59, 60, 59, 62,121,122,121,122,121,122,121,122,123, 68},
    {68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68},
};

// Map data from map3.asm (also used as PASSED_DATA initial values)
const uint8_t map3_data[WIN_ROW + 1][WIN_COL] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  3},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  4},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  5},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 13},
    {9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,10,  6},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  7},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  8},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0},
};

int is_passed(int x, int y) {
    if ((unsigned)x >= WIN_COL) return 0;
    if ((unsigned)y >= WIN_ROW) return 0;
    if (passed_data[y][x]) return 0;
    return 1;
}

int is_passed_player(int x, int y) {
    if ((unsigned)x >= WIN_COL) return 0;
    if ((unsigned)y >= WIN_ROW) return 0;
    if (state_data[y][x] == BOMB_FLAG) return 0;
    if (passed_data[y][x]) return 0;
    return 1;
}

void start_game(void) {
    // Player 0 at grid (7, 6)
    players[0].graph = res_huoying;
    players[0].dir = 2;
    players[0].pat = 0;
    players[0].x = 0x0700;
    players[0].y = 0x0600;
    players[0].tx = 0x0700;
    players[0].ty = 0x0600;
    players[0].ani = 0;
    players[0].v = 0x20;

    // Boss at grid (11, 6)
    players[1].graph = res_boss;
    players[1].dir = 1;
    players[1].pat = 0;
    players[1].x = 0x0B00;
    players[1].y = 0x0600;
    players[1].tx = 0x0B00;
    players[1].ty = 0x0600;
    players[1].ani = 0;
    players[1].v = 0x08;

    memset(bombs, 0, sizeof(bombs));
    memset(powers, 0, sizeof(powers));
    memset(state_data, 0, sizeof(state_data));

    // Initialize passed_data from map3 (non-zero = impassable)
    for (int r = 0; r < WIN_ROW; r++)
        for (int c = 0; c < WIN_COL; c++)
            passed_data[r][c] = map3_data[r][c];

    player_hp = 1;
    boss_hp = BOSS_MAX_HP;
    player_noharm = 0;
    boss_noharm = 0;

    football_tc = FOOTBALL_TIME * UPDATE_TIMES;
    football_num = 0;
    football_max_num = 3;
    football_inc_count = FOOTBALL_INC_TIME * UPDATE_TIMES;

    is_start_game = 1;
}

void game_update(void) {
    // Damage logic (from ai.c Update())
    if (player_noharm > 0) {
        player_noharm--;
    } else {
        Player *r = &players[0];
        uint16_t x = (r->x + 0x80) >> 8;
        uint16_t y = (r->y + 0x80) >> 8;
        if (x < WIN_COL && y < WIN_ROW && state_data[y][x] == POWER_FLAG) {
            player_noharm = UPDATE_TIMES * NOHARM_TIME;
            if (player_hp > 0) player_hp--;
        }
    }
    if (boss_noharm > 0) {
        boss_noharm--;
    } else {
        Player *r = &players[1];
        uint16_t x = (r->x + 0x80) >> 8;
        uint16_t y = (r->y + 0x80) >> 8;
        if (x < WIN_COL && y < WIN_ROW && state_data[y][x] == POWER_FLAG) {
            boss_noharm = UPDATE_TIMES * NOHARM_TIME;
            if (boss_hp > 0) boss_hp--;
        }
    }
}

void update_player(Player *p) {
    uint16_t v = p->v;

    // Move X toward TX
    if (p->x != p->tx) {
        if (p->x < p->tx) {
            p->dir = 2; // right
            p->x += v;
            if (p->x > p->tx) p->x = p->tx;
        } else {
            p->dir = 1; // left
            p->x -= v;
            if (p->x < p->tx || p->x > 0xF000) p->x = p->tx; // underflow check
        }
        goto move_anim;
    }

    // Move Y toward TY
    if (p->y != p->ty) {
        if (p->y < p->ty) {
            p->dir = 0; // down
            p->y += v;
            if (p->y > p->ty) p->y = p->ty;
        } else {
            p->dir = 3; // up
            p->y -= v;
            if (p->y < p->ty || p->y > 0xF000) p->y = p->ty;
        }
        goto move_anim;
    }

    // At target - stop animation if pat is 0
    if (p->pat == 0) return;

move_anim:
    p->ani++;
    if (p->ani >= 6) {
        p->ani = 0;
        p->pat = (p->pat + 1) & 3;
    }
}

// Find an empty bomb slot
static int find_empty_bomb(void) {
    for (int i = 0; i < TOTAL_BOMB; i++) {
        if (!bombs[i].used) {
            bombs[i].used = 1;
            return i;
        }
    }
    return -1;
}

// Find an empty power slot
static int find_empty_power(void) {
    for (int i = 0; i < TOTAL_POWER; i++) {
        if (!powers[i].used) {
            powers[i].used = 1;
            return i;
        }
    }
    return -1;
}

// Explosion in one direction (from Bombing macro)
// Faithfully mirrors the ASM: checks NEXT cell to determine through vs end sprite
static void bombing_dir(Bomb *b, int dx, int dy, int pat_base) {
    int bomb_power = b->power;
    // Note: original does NOT round with +0x80 here (unlike center explosion)
    int bx = b->x >> 8;
    int by = b->y >> 8;

    // ax,bx track "current" cell; cx,cy track "next" cell
    int ax = bx, ay = by;
    int cx = bx + dx, cy = by + dy;

    while (bomb_power > 0) {
        // Save current as (ax, ay), advance (cx, cy) to next
        ax = cx; ay = cy;
        cx += dx; cy += dy;

        if (is_passed(cx, cy)) {
            // THROUGH: next cell is passable -> place power at (ax, ay)
            int pi = find_empty_power();
            if (pi < 0) break;

            if (bomb_power > 1) {
                powers[pi].pat = pat_base + 4; // middle segment
            } else {
                powers[pi].pat = pat_base; // end cap
            }
            powers[pi].x = ax << 8;
            powers[pi].y = ay << 8;
            powers[pi].count = POWER_TIME * UPDATE_TIMES;

            if ((unsigned)ax < WIN_COL && (unsigned)ay < WIN_ROW)
                state_data[ay][ax] = POWER_FLAG;
        } else {
            // Not through: check if current cell (ax, ay) is passable
            if (!is_passed(ax, ay)) break; // wall, stop

            int pi = find_empty_power();
            if (pi < 0) break;
            powers[pi].pat = pat_base; // end cap
            powers[pi].x = ax << 8;
            powers[pi].y = ay << 8;
            powers[pi].count = POWER_TIME * UPDATE_TIMES;

            if ((unsigned)ax < WIN_COL && (unsigned)ay < WIN_ROW)
                state_data[ay][ax] = POWER_FLAG;

            bomb_power = 1; // will decrement to 0 and exit
        }

        bomb_power--;
    }
}

void update_bomb(Bomb *b) {
    // Check if sitting on an explosion (chain reaction)
    int bx = b->x >> 8;
    int by = b->y >> 8;
    if ((unsigned)bx < WIN_COL && (unsigned)by < WIN_ROW) {
        if (state_data[by][bx] == POWER_FLAG && b->count > 1) {
            b->count = 1;
        }
    }

    b->count--;
    if (b->count == 0) {
        b->used = 0;

        // Explode - center
        int cx = (b->x + 0x80) & 0xFF00;
        int cy = (b->y + 0x80) & 0xFF00;
        int pi = find_empty_power();
        if (pi >= 0) {
            powers[pi].pat = 8; // center
            powers[pi].x = cx;
            powers[pi].y = cy;
            powers[pi].count = POWER_TIME * UPDATE_TIMES;

            int gx = cx >> 8;
            int gy = cy >> 8;
            if ((unsigned)gx < WIN_COL && (unsigned)gy < WIN_ROW)
                state_data[gy][gx] = POWER_FLAG;
        }

        // Explode in 4 directions: down(0), left(1), right(2), up(3)
        bombing_dir(b, 0, 1, 0);
        bombing_dir(b, -1, 0, 1);
        bombing_dir(b, 1, 0, 2);
        bombing_dir(b, 0, -1, 3);
        return;
    }

    // Animation
    b->ani++;
    if (b->ani >= 6) {
        b->ani = 0;
        b->pat = (b->pat + 1) & 3;
    }

    // Jump movement
    if (b->jump_count <= 0) return;
    b->jump_count--;

    if (b->jump_count == 0) {
        // Landing: set BombFlag at target
        int tx = b->tx >> 8;
        int ty = b->ty >> 8;
        if ((unsigned)tx < WIN_COL && (unsigned)ty < WIN_ROW)
            state_data[ty][tx] = BOMB_FLAG;
    }

    // Interpolate position toward target
    // Original: ax = (jump_count * x + tx) / (jump_count + 1)
    if (b->jump_count > 0) {
        uint32_t jc = b->jump_count;
        b->x = (uint16_t)((jc * b->x + b->tx) / (jc + 1));
        b->y = (uint16_t)((jc * b->y + b->ty) / (jc + 1));
    } else {
        b->x = b->tx;
        b->y = b->ty;
    }
}

// Kick football - internal function
void tq_kick(int ax, int ay, int cx, int cy) {
    // Check if there's a football at (cx, cy)
    if ((unsigned)cx >= WIN_COL || (unsigned)cy >= WIN_ROW) return;
    if (state_data[cy][cx] != BOMB_FLAG) return;

    // Clear the flag
    state_data[cy][cx] = 0;

    // Find the bomb at this position
    Bomb *fb = NULL;
    for (int i = 0; i < TOTAL_BOMB; i++) {
        if (!bombs[i].used) continue;
        if ((bombs[i].x >> 8) == (unsigned)cx && (bombs[i].y >> 8) == (unsigned)cy) {
            fb = &bombs[i];
            break;
        }
    }
    if (!fb) return;

    // Kick it in direction (ax, ay) up to TQP cells
    fb->jump_count = 1;
    int kx = cx, ky = cy;
    for (int i = 0; i < TQP; i++) {
        kx += ax;
        ky += ay;
        if (!is_passed_player(kx, ky)) break;
        fb->tx = kx << 8;
        fb->ty = ky << 8;
        fb->jump_count++;
    }
}

void update_football(void) {
    // Increase max footballs over time
    if (football_max_num < TOTAL_BOMB) {
        football_inc_count--;
        if (football_inc_count == 0) {
            football_inc_count = FOOTBALL_INC_TIME * UPDATE_TIMES;
            football_max_num++;
        }
    }

    football_tc--;
    if (football_tc != 0) return;
    football_tc = FOOTBALL_TIME * UPDATE_TIMES;
    football_num = football_max_num;

    while (football_num > 0) {
        // Pick random target cell
        int tcx, tcy;
        int attempts = 0;
        do {
            tcx = game_rand() % WIN_COL;
            tcy = game_rand() % WIN_ROW;
            attempts++;
            if (attempts > 1000) goto done_spawning;
        } while (!is_passed_player(tcx, tcy));

        // Spawn from left or right edge
        uint16_t start_x;
        if (tcx < WIN_COL / 2) {
            start_x = 0; // from left
        } else {
            start_x = (WIN_COL - 1) << 8; // from right
        }

        int bi = find_empty_bomb();
        if (bi < 0) goto done_spawning;

        Bomb *b = &bombs[bi];
        b->graph = res_football;
        b->power = 3;
        b->count = BOMB_TIME * UPDATE_TIMES;
        b->pat = 0;
        b->x = start_x;
        b->tx = tcx << 8;
        b->ty = tcy << 8;
        b->ani = 0;

        // Random start Y
        b->y = (game_rand() % WIN_ROW) << 8;

        // Compute jump count based on distance
        uint16_t dx_abs, dy_abs;
        if (b->x > b->tx)
            dx_abs = b->x - b->tx;
        else
            dx_abs = b->tx - b->x;

        if (b->y > b->ty)
            dy_abs = b->y - b->ty;
        else
            dy_abs = b->ty - b->y;

        // Original shifts by 8 and adds, then adds 8
        b->jump_count = ((dx_abs >> 8) + (dy_abs >> 8)) + 8;

        football_num--;
    }
done_spawning:
    return;
}

// AI cost map
static uint16_t cost_map[WIN_ROW][WIN_COL];

static uint16_t get_cost(int x, int y) {
    if ((unsigned)x >= WIN_COL) return 0;
    if ((unsigned)y >= WIN_ROW) return 0;
    return cost_map[y][x];
}

static int is_passed_ai(int x, int y) {
    if ((unsigned)x >= WIN_COL) return 0;
    if ((unsigned)y >= WIN_ROW) return 0;
    if (passed_data[y][x]) return 0;
    if (state_data[y][x]) return 0;
    return 1;
}

static void power_go(Bomb *b, int ax, int ay) {
    int power = b->power;
    int x = (b->x + 0x80) >> 8;
    int y = (b->y + 0x80) >> 8;
    for (int i = 0; i < power; i++) {
        x += ax;
        y += ay;
        if (!is_passed_ai(x, y)) break;
        cost_map[y][x] += power;
        power--;
    }
}

void game_ai(void) {
    Player *ai = &players[1];
    if (ai->x != ai->tx || ai->y != ai->ty) return;

    // Build cost map
    for (int r = 0; r < WIN_ROW; r++) {
        for (int c = 0; c < WIN_COL; c++) {
            cost_map[r][c] = 0;
            if (state_data[r][c]) cost_map[r][c] += 5;
        }
    }
    for (int i = 0; i < TOTAL_BOMB; i++) {
        if (!bombs[i].used) continue;
        int x = (bombs[i].x + 0x80) >> 8;
        int y = (bombs[i].y + 0x80) >> 8;
        if ((unsigned)x < WIN_COL && (unsigned)y < WIN_ROW)
            cost_map[y][x] += bombs[i].power;
        power_go(&bombs[i], 0, 1);
        power_go(&bombs[i], -1, 0);
        power_go(&bombs[i], 1, 0);
        power_go(&bombs[i], 0, -1);
    }

    int x = (ai->x + 0x80) >> 8;
    int y = (ai->y + 0x80) >> 8;

    // Cost in 4 directions: 0=down, 1=left, 2=right, 3=up
    uint16_t costF[4];
    costF[0] = get_cost(x-1, y+1) + get_cost(x, y+1) + get_cost(x+1, y+1);
    costF[3] = get_cost(x-1, y-1) + get_cost(x, y-1) + get_cost(x+1, y-1);
    costF[1] = get_cost(x-1, y-1) + get_cost(x-1, y) + get_cost(x-1, y+1);
    costF[2] = get_cost(x+1, y-1) + get_cost(x+1, y) + get_cost(x+1, y+1);

    uint8_t dir[4] = {0, 1, 2, 3};

    // Bubble sort by cost (ascending)
    for (int i = 0; i < 4; i++) {
        for (int j = 1; j < 4 - i; j++) {
            if (costF[j-1] > costF[j]) {
                uint16_t tc = costF[j-1]; costF[j-1] = costF[j]; costF[j] = tc;
                uint8_t td = dir[j-1]; dir[j-1] = dir[j]; dir[j] = td;
            }
        }
    }

    // If safe, chase the player
    if (costF[2] == 0) {
        Player *r = &players[0];
        int q = 0;
        if (r->y > ai->y) dir[q++] = 0;
        if (r->x < ai->x) dir[q++] = 1;
        if (r->x > ai->x) dir[q++] = 2;
        if (r->y < ai->y) dir[q++] = 3;
    }

    // Try to move in best direction
    for (int i = 0; i < 4; i++) {
        int nx = ((ai->x + 0x80) >> 8) & 0xFF;
        int ny = ((ai->y + 0x80) >> 8) & 0xFF;

        switch (dir[i]) {
            case 0: ny++; break;
            case 1: nx--; break;
            case 2: nx++; break;
            case 3: ny--; break;
        }

        if (!is_passed_ai(nx, ny)) continue;
        if (nx == 0 || ny == 0) continue;
        ai->tx = nx << 8;
        ai->ty = ny << 8;
        break;
    }
}

void boss_skill(void) {
    Player *boss = &players[1];
    int cx = (boss->x + 0x80) >> 8;
    int cy = (boss->y + 0x80) >> 8;

    // Kick in 8 directions
    static const int dirs[8][2] = {
        {0,1}, {-1,0}, {1,0}, {0,-1},
        {-1,-1}, {1,-1}, {1,1}, {-1,1}
    };
    for (int i = 0; i < 8; i++) {
        tq_kick(dirs[i][0], dirs[i][1], cx + dirs[i][0], cy + dirs[i][1]);
    }
}

void update_boss(void) {
    if (boss_hp == 0) return;

    boss_skill();
    game_ai();
    update_player(&players[1]);
}

void update_power(void) {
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
    }
}
