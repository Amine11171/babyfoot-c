#include "../include/game.h"

#define SKILL_COOLDOWN 180 

const char *skill_name(SkillType s)
{
    switch (s) {
        case SKILL_SPEED:     return "VITESSE";
        case SKILL_MULTIBALL: return "MULTIBALL";
        case SKILL_SHIELD:    return "BOUCLIER";
        case SKILL_FREEZE:    return "FREEZE";
        default:              return "AUCUNE";
    }
}

void use_skill(GameState *gs, int player_idx)
{
    Player *p = &gs->players[player_idx];
    if (!p->skill_ready || p->skill_cd > 0) return;

    int opponent = 1 - player_idx;

    switch (p->skill) {
        case SKILL_SPEED:
            for (int i = 0; i < gs->ball_count; i++) {
                gs->balls[i].vx *= 1.6f;
                gs->balls[i].vy *= 1.4f;
                gs->balls[i].speed_boost = 1;
            }
            break;

        case SKILL_MULTIBALL:
            add_ball(gs);
            break;

        case SKILL_SHIELD:
            p->shield = 90;
            break;

        case SKILL_FREEZE:
            gs->players[opponent].frozen = 60;
            break;

        default:
            break;
    }
    p->skill_ready = 0;
    p->skill_cd    = SKILL_COOLDOWN;
}

void update_skill_cooldowns(GameState *gs)
{
    for (int i = 0; i < MAX_PLAYERS; i++) {
        Player *p = &gs->players[i];

        if (p->skill_cd > 0) {
            p->skill_cd--;
            if (p->skill_cd == 0)
                p->skill_ready = 1;
        }
        if (p->frozen > 0) p->frozen--;
        if (p->shield > 0) p->shield--;
    }
}
