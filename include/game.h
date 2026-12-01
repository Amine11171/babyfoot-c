#ifndef GAME_H
#define GAME_H

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH        60
#define HEIGHT       24
#define MAX_BALLS    5
#define MAX_WALLS    8
#define MAX_PLAYERS  2
#define WIN_SCORE    5
#define BOSS_HP      10

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BG_BLUE "\033[44m"
#define BG_GREEN "\033[42m"

typedef struct {
    float x, y;
    float vx, vy;
    int   active;
    int   speed_boost; 
} Ball;

typedef struct {
    int x, y;
    int active;
} Wall;

typedef enum {
    SKILL_NONE = 0,
    SKILL_SPEED,      
    SKILL_MULTIBALL,   
    SKILL_SHIELD,      
    SKILL_FREEZE       
} SkillType;

typedef struct {
    int       x;
    float     y;          
    int       bar_len;     
    int       score;
    int       frozen;      
    int       shield;    
    SkillType skill;       
    int       skill_ready; 
    int       skill_cd;   
    char      name[32];
    int       is_boss;     
    int       boss_hp;
} Player;

typedef enum {
    TERRAIN_CLASSIC = 0,
    TERRAIN_PENTAGON,
    TERRAIN_CHAOS,
    TERRAIN_BOSS
} TerrainType;

typedef struct {
    Ball        balls[MAX_BALLS];
    int         ball_count;
    Wall        walls[MAX_WALLS];
    int         wall_count;
    Player      players[MAX_PLAYERS];
    TerrainType terrain;
    int         frame;
    int         running;
    int         paused;
    int         level;
} GameState;

void init_game(GameState *gs, TerrainType terrain, int vs_boss);
void init_terrain(GameState *gs);
void reset_ball(GameState *gs, int idx);
void add_ball(GameState *gs);

int  kbhit(void);
int  getch_nb(void);
void set_raw_mode(int enable);
void handle_input(GameState *gs);

void update_balls(GameState *gs);
void update_boss_ai(GameState *gs);
void check_collisions(GameState *gs);
void apply_bonus(GameState *gs, int ball_idx);

void clear_screen(void);
void render(const GameState *gs);
void render_hud(const GameState *gs);
void render_game_over(const GameState *gs, int winner);

void assign_skill(Player *p);
void use_skill(GameState *gs, int player_idx);
void update_skill_cooldowns(GameState *gs);
const char *skill_name(SkillType s);

int  show_menu(void);
TerrainType choose_terrain(void);
int  choose_mode(void);

#endif 
