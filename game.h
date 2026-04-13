#ifndef GAME_H
#define GAME_H

#include <stdint.h>

#define WIN_COL 20
#define WIN_ROW 12
#define GRID_WIDTH 16
#define UPDATE_TIMES 60
#define SCREEN_W (WIN_COL * GRID_WIDTH)  // 320
#define SCREEN_H 200

#define BOSS_MAX_HP 5
#define POWER_TIME 1
#define BOMB_TIME 4
#define FOOTBALL_TIME 3
#define FOOTBALL_INC_TIME 9
#define TQP 5
#define NOHARM_TIME 3

#define BOMB_FLAG 0x01
#define POWER_FLAG 0x02

#define TOTAL_BOMB 20
#define TOTAL_POWER (WIN_COL * WIN_ROW)

#define TRANSPARENT_COLOR 0xE3

// Sprite sizes
#define PLAYER_W 40
#define PLAYER_H 40
#define BOMB_SPRITE_SIZE 18

// Player velocity
#define PLAYER_VV 0x80

typedef struct {
    uint8_t *graph;
    uint16_t dir;
    uint16_t pat;
    uint16_t x, y;
    uint16_t tx, ty;
    uint16_t ani;
    uint16_t v;
} Player;

typedef struct {
    uint8_t *graph;
    uint8_t used;
    uint8_t power;
    uint16_t count;
    uint16_t pat;
    uint16_t x, y;
    uint16_t tx, ty;
    uint16_t ani;
    uint16_t jump_count;
} Bomb;

typedef struct {
    uint8_t used;
    uint16_t pat;
    uint16_t count;
    uint16_t x, y;
} PowerEffect;

// Game state
extern Player players[2];
extern Bomb bombs[TOTAL_BOMB];
extern PowerEffect powers[TOTAL_POWER];
extern uint8_t passed_data[WIN_ROW][WIN_COL];
extern uint8_t state_data[WIN_ROW][WIN_COL];
extern uint8_t player_hp;
extern uint8_t boss_hp;
extern uint16_t player_noharm;
extern uint16_t boss_noharm;
extern uint8_t is_start_game;

// Football state
extern uint16_t football_tc;
extern uint8_t football_num;
extern uint8_t football_max_num;
extern uint16_t football_inc_count;

// Resources
extern uint8_t *res_mappic;
extern uint8_t *res_huoying;
extern uint8_t *res_boss;
extern uint8_t *res_football;
extern uint8_t *res_people;
extern uint8_t *res_power;
extern uint8_t *res_win;
extern uint8_t *res_lose;
extern uint8_t *res_title;

// Map data
extern const uint8_t map0_data[WIN_ROW + 1][WIN_COL];
extern const uint8_t map3_data[WIN_ROW + 1][WIN_COL];

// PRNG
extern uint16_t rand_seed;
uint16_t game_rand(void);
void game_srand(void);

// Game functions
void start_game(void);
void game_update(void);
void game_ai(void);
void update_football(void);
void update_bomb(Bomb *b);
void update_player(Player *p);
void update_boss(void);
void update_power(void);
int is_passed(int x, int y);
int is_passed_player(int x, int y);
void tq_kick(int ax, int ay, int cx, int cy);
void boss_skill(void);

// Key input (set by main.c)
extern int key_pressed;      // scancode of last key, 0 if none
extern int key_available;     // non-zero if a key is available

#endif
