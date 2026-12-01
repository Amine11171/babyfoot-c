#include "../include/game.h"

void apply_bonus(GameState *gs, int ball_idx)
{
    Ball *b = &gs->balls[ball_idx];
    int r = rand() % 10;

    if (r == 0) {
        //balle rapide
        b->vx *= 1.5f;
        b->vy *= 1.5f;
        b->speed_boost = 1;
    } else if (r == 1 && gs->ball_count < MAX_BALLS) {
        //plusieurs balles
        add_ball(gs);
    }
    b->vy += (float)(rand() % 5 - 2) * 0.15f;
    if (b->vy >  2.0f) b->vy =  2.0f;
    if (b->vy < -2.0f) b->vy = -2.0f;
}

//Boss suit la balle
void update_boss_ai(GameState *gs)
{
    Player *boss = &gs->players[1];
    if (!boss->is_boss || boss->frozen) return;

     //la plus proche
    float best_y = HEIGHT / 2.0f;
    float best_dist = 9999.0f;
    for (int i = 0; i < gs->ball_count; i++) {
        Ball *b = &gs->balls[i];
        if (!b->active) continue;
        float dist = (b->x - boss->x) * (b->x - boss->x);
        if (dist < best_dist) {
            best_dist = dist;
            best_y    = b->y;
        }
    }

    //difficulté augmente 
    float speed = 0.4f + gs->level * 0.15f;
    float target = best_y - boss->bar_len / 2.0f;

    if (boss->y < target - 0.5f) boss->y += speed;
    if (boss->y > target + 0.5f) boss->y -= speed;

    if (boss->y < 1)                      boss->y = 1;
    if (boss->y + boss->bar_len > HEIGHT - 1)
        boss->y = HEIGHT - 1 - boss->bar_len;

    if (boss->skill_ready && rand() % 300 == 0) {
        extern void use_skill(GameState *, int);
        use_skill(gs, 1);
    }
}

void update_balls(GameState *gs)
{
    for (int i = 0; i < gs->ball_count; i++) {
        Ball *b = &gs->balls[i];
        if (!b->active) continue;

        b->x += b->vx;
        b->y += b->vy;

        if (b->y <= 1.0f) {
            b->y  = 1.0f;
            b->vy = -b->vy;
        }
        if (b->y >= HEIGHT - 1.0f) {
            b->y  = HEIGHT - 1.0f;
            b->vy = -b->vy;
        }
    }
}

void check_collisions(GameState *gs)
{
    for (int i = 0; i < gs->ball_count; i++) {
        Ball   *b  = &gs->balls[i];
        if (!b->active) continue;

        for (int p = 0; p < MAX_PLAYERS; p++) {
            Player *pl = &gs->players[p];

            int hit = 0;
            if (p == 0 && b->x <= pl->x + 1 && b->x >= pl->x - 0) hit = 1;
            if (p == 1 && b->x >= pl->x - 1 && b->x <= pl->x + 1) hit = 1;

            if (hit) {
                if (b->y >= pl->y && b->y <= pl->y + pl->bar_len) {
                    if (pl->shield > 0) {
                        b->vx = -b->vx * 1.2f;
                        b->x  += b->vx * 2;
                        continue;
                    }
                    b->vx = -b->vx;
                    b->x  += b->vx * 1.5f;
                    apply_bonus(gs, i);
                }
            }
        }

        for (int w = 0; w < gs->wall_count; w++) {
            Wall *wall = &gs->walls[w];
            if (!wall->active) continue;
            float dx = b->x - wall->x;
            float dy = b->y - wall->y;
            if (dx*dx + dy*dy < 2.0f) {
                b->vx = -b->vx;
                b->vy = -b->vy;
                if (gs->terrain == TERRAIN_CHAOS || gs->terrain == TERRAIN_BOSS)
                    wall->active = 0;
            }
        }

        if (b->x < 0) {
            Player *scorer = &gs->players[1];
            if (scorer->is_boss) {
                //perd des HP
                scorer->boss_hp--;
                if (scorer->boss_hp <= 0) {
                    gs->running = 0;
                    return;
                }
            } else {
                scorer->score++;
            }
            if (gs->ball_count > 1) {
                b->active = 0;
                gs->ball_count--;
                if (i < gs->ball_count)
                    gs->balls[i] = gs->balls[gs->ball_count];
                i--;
            } else {
                reset_ball(gs, 0);
            }
        }

        if (b->x > WIDTH) {
            gs->players[0].score++;
            if (gs->ball_count > 1) {
                b->active = 0;
                gs->ball_count--;
                if (i < gs->ball_count)
                    gs->balls[i] = gs->balls[gs->ball_count];
                i--;
            } else {
                reset_ball(gs, 0);
            }
        }
    }

    for (int p = 0; p < MAX_PLAYERS; p++) {
        if (!gs->players[p].is_boss && gs->players[p].score >= WIN_SCORE) {
            gs->running = 0;
        }
    }
}
