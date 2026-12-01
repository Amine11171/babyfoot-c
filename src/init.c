#include "../include/game.h"

//balle au centre
void reset_ball(GameState *gs, int idx)
{
    Ball *b = &gs->balls[idx];
    b->x = WIDTH  / 2.0f;
    b->y = HEIGHT / 2.0f;
    float dir = (rand() % 2 == 0) ? 1.0f : -1.0f;
    b->vx = dir * (0.6f + (rand() % 4) * 0.1f);
    b->vy = (float)(rand() % 5 - 2) * 0.3f;
    b->active      = 1;
    b->speed_boost = 0;
}

//balle supplémentaire
void add_ball(GameState *gs)
{
    if (gs->ball_count >= MAX_BALLS) return;
    reset_ball(gs, gs->ball_count);
    gs->ball_count++;
}

void init_terrain(GameState *gs)
{
    gs->wall_count = 0;
    memset(gs->walls, 0, sizeof(gs->walls));

    switch (gs->terrain) {
        case TERRAIN_CHAOS: {
            int n = 4 + rand() % 3;
            for (int i = 0; i < n && i < MAX_WALLS; i++) {
                gs->walls[i].x = WIDTH/4 + rand() % (WIDTH/2);
                gs->walls[i].y = 3       + rand() % (HEIGHT - 6);
                gs->walls[i].active = 1;
                gs->wall_count++;
            }
            break;
        }
        case TERRAIN_PENTAGON: {
            int cx = WIDTH/2, cy = HEIGHT/2, r = 7;
            for (int i = 0; i < 5; i++) {
                double angle = 2.0 * 3.14159 * i / 5.0 - 3.14159/2.0;
                gs->walls[i].x = (int)(cx + r * 1.8 * __builtin_cos(angle));
                gs->walls[i].y = (int)(cy + r * __builtin_sin(angle));
                gs->walls[i].active = 1;
                gs->wall_count = i + 1;
            }
            break;
        }
        case TERRAIN_BOSS:
            gs->walls[0] = (Wall){WIDTH/2, HEIGHT/3,     1};
            gs->walls[1] = (Wall){WIDTH/2, 2*HEIGHT/3,   1};
            gs->wall_count = 2;
            break;
        default:
            break; 
    }
}

//compétence aléatoires boss
void assign_skill(Player *p)
{
    p->skill       = (SkillType)(1 + rand() % 4);
    p->skill_ready = 1;
    p->skill_cd    = 0;
}

void init_game(GameState *gs, TerrainType terrain, int vs_boss)
{
    memset(gs, 0, sizeof(GameState));
    srand((unsigned)time(NULL));

    gs->terrain    = vs_boss ? TERRAIN_BOSS : terrain;
    gs->running    = 1;
    gs->level      = 1;
    gs->ball_count = 1;

    Player *p1 = &gs->players[0];
    p1->x       = 2;
    p1->y       = HEIGHT / 2.0f - 2;
    p1->bar_len = 5;
    p1->score   = 0;
    snprintf(p1->name, sizeof(p1->name), "Joueur 1");
    assign_skill(p1);

    //joueur 2/boss
    Player *p2 = &gs->players[1];
    p2->x       = WIDTH - 3;
    p2->y       = HEIGHT / 2.0f - 2;
    p2->bar_len = 5;
    p2->score   = 0;
    if (vs_boss) {
        snprintf(p2->name, sizeof(p2->name), "BOSS");
        p2->is_boss  = 1;
        p2->boss_hp  = BOSS_HP;
        p2->bar_len  = 4; 
        p2->skill    = SKILL_SPEED;
        p2->skill_ready = 1;
    } else {
        snprintf(p2->name, sizeof(p2->name), "Joueur 2");
        assign_skill(p2);
    }

    init_terrain(gs);
    reset_ball(gs, 0);

    //choix des compétences 
    if (!vs_boss) {
        extern void choose_player_skill(Player *, int);
        choose_player_skill(p1, 0);
        choose_player_skill(p2, 1);
    } else {
        extern void choose_player_skill(Player *, int);
        choose_player_skill(p1, 0);
    }
}
