#include "../include/game.h"

void clear_screen(void)
{
    printf("\033[H\033[2J");
    fflush(stdout);
}

//Score, compétencees, HP du boss
void render_hud(const GameState *gs)
{
    const Player *p1 = &gs->players[0];
    const Player *p2 = &gs->players[1];

    //score
    printf(BOLD);
    printf("  " CYAN "%s" RESET BOLD, p1->name);

    //compétence
    if (p1->skill_ready)
        printf(" [" GREEN "%s✓" RESET BOLD "]", skill_name(p1->skill));
    else
        printf(" [" RED "%s %d" RESET BOLD "]", skill_name(p1->skill), p1->skill_cd / 30);

    if (p1->shield > 0) printf(YELLOW " 🛡" RESET BOLD);
    if (p1->frozen > 0) printf(CYAN   " ❄" RESET BOLD);

    //score
    printf("  " WHITE "%d" RESET BOLD " - " WHITE "%d" RESET BOLD "  ", p1->score, p2->score);

    //boss
    if (p2->is_boss) {
        printf(RED "BOSS HP: ");
        for (int i = 0; i < p2->boss_hp; i++) printf("♥");
        printf(RESET);
    } else {
        if (p2->skill_ready)
            printf("[" GREEN "%s✓" RESET BOLD "]", skill_name(p2->skill));
        else
            printf("[" RED "%s %d" RESET BOLD "]", skill_name(p2->skill), p2->skill_cd / 30);
        printf(" " CYAN "%s" RESET, p2->name);
    }

    if (p2->shield > 0) printf(YELLOW " 🛡" RESET);
    if (p2->frozen > 0) printf(CYAN   " ❄" RESET);

    printf(RESET "\n");

    //terrain
    const char *terrain_names[] = {"Classique", "Pentagone", "Chaos", "Boss"};
    printf(BOLD WHITE "  Terrain: " RESET "%s", terrain_names[gs->terrain]);
    printf("  Balles: %d", gs->ball_count);
    if (gs->paused) printf(YELLOW BOLD "  [PAUSE]" RESET);
    printf(RESET "\n");
}

void render(const GameState *gs)
{
    char grid[HEIGHT][WIDTH + 1];
    char color[HEIGHT][WIDTH]; 

    memset(color, 0, sizeof(color));

    //fond
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1)
                grid[y][x] = (x % 2 == 0) ? '=' : '-';
            else if (x == 0 || x == WIDTH - 1)
                grid[y][x] = '|';
            else if (x == WIDTH / 2)
                grid[y][x] = (y % 3 == 0) ? ':' : ' ';
            else
                grid[y][x] = ' ';
        }
        grid[y][WIDTH] = '\0';
    }

    // zone pour marquer les buts
    int mid = HEIGHT / 2;
    int gap = 3;
    for (int y = 0; y < HEIGHT; y++) {
        if (y < mid - gap || y > mid + gap) {
            grid[y][0]         = '#';
            grid[y][WIDTH - 1] = '#';
        }
    }

    //murs intérieurs
    for (int w = 0; w < gs->wall_count; w++) {
        const Wall *wall = &gs->walls[w];
        if (!wall->active) continue;
        int wx = wall->x, wy = wall->y;
        if (wx >= 0 && wx < WIDTH && wy >= 0 && wy < HEIGHT) {
            grid[wy][wx] = 'X';
            color[wy][wx] = 3; 
        }
    }

    //joueurs
    for (int p = 0; p < MAX_PLAYERS; p++) {
        const Player *pl = &gs->players[p];
        for (int j = 0; j < pl->bar_len; j++) {
            int bx = pl->x;
            int by = (int)(pl->y) + j;
            if (by >= 0 && by < HEIGHT && bx >= 0 && bx < WIDTH) {
                if (pl->is_boss)
                    grid[by][bx] = (j == 0 || j == pl->bar_len - 1) ? ']' : ']';
                else
                    grid[by][bx] = (p == 0) ? '[' : ']';
                color[by][bx] = (p == 0) ? 1 : (pl->is_boss ? 2 : 4);
                if (pl->shield > 0 && p == 0 && bx + 1 < WIDTH) {
                    grid[by][bx + 1] = '|';
                    color[by][bx + 1] = 3;
                }
                if (pl->shield > 0 && p == 1 && bx - 1 >= 0) {
                    grid[by][bx - 1] = '|';
                    color[by][bx - 1] = 3;
                }
            }
        }
        if (pl->frozen > 0) {
            int by = (int)(pl->y) + pl->bar_len / 2;
            int bx = pl->x;
            if (by >= 0 && by < HEIGHT && bx >= 0 && bx < WIDTH) {
                grid[by][bx] = '*';
                color[by][bx] = 1;
            }
        }
    }

    //balles
    for (int i = 0; i < gs->ball_count; i++) {
        const Ball *b = &gs->balls[i];
        if (!b->active) continue;
        int bx = (int)(b->x + 0.5f);
        int by = (int)(b->y + 0.5f);
        if (bx > 0 && bx < WIDTH - 1 && by > 0 && by < HEIGHT - 1) {
            grid[by][bx] = b->speed_boost ? '*' : 'O';
            color[by][bx] = b->speed_boost ? 2 : 3;
        }
    }

    printf("\033[H"); 

    render_hud(gs);
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("  ");
        for (int x = 0; x < WIDTH; x++) {
            char c = grid[y][x];
            int  col = color[y][x];
            switch (col) {
                case 1: printf(CYAN  BOLD "%c" RESET, c); break;
                case 2: printf(RED   BOLD "%c" RESET, c); break;
                case 3: printf(YELLOW BOLD "%c" RESET, c); break;
                case 4: printf(GREEN BOLD "%c" RESET, c); break;
                default:
                    if (c == '|' || c == '=' || c == '-')
                        printf(WHITE "%c" RESET, c);
                    else if (c == '#')
                        printf(MAGENTA BOLD "%c" RESET, c);
                    else if (c == ':')
                        printf(BLUE "%c" RESET, c);
                    else
                        printf("%c", c);
            }
        }
        printf("\n");
    }

    printf("\n  " WHITE "J1: W/S=déplacer  E=compétence" RESET);
    if (!gs->players[1].is_boss)
        printf("  " WHITE "J2: I/K=déplacer  O=compétence" RESET);
    printf("  " YELLOW "P=pause  Q=quitter" RESET "\n");
    fflush(stdout);
}

void render_game_over(const GameState *gs, int winner)
{
    clear_screen();
    printf("\n\n");

    if (winner == -1) {
        printf(BOLD RED   "  ══ PARTIE ABANDONNÉE ══\n" RESET);
    } else if (gs->players[winner].is_boss && gs->players[winner].boss_hp <= 0) {
        printf(BOLD GREEN "  ══ BOSS VAINCU ! FÉLICITATIONS ! ══\n" RESET);
    } else if (gs->players[winner].is_boss) {
        printf(BOLD RED   "  ══ LE BOSS A GAGNÉ... ══\n" RESET);
    } else {
        printf(BOLD GREEN "  ══ %s GAGNE ! ══\n" RESET, gs->players[winner].name);
    }

    printf("\n");
    printf("  Score final : " CYAN "%s" RESET " %d - %d " GREEN "%s" RESET "\n",
           gs->players[0].name, gs->players[0].score,
           gs->players[1].score, gs->players[1].name);

    if (gs->players[1].is_boss) {
        printf("  HP restants du boss : " RED "%d/%d" RESET "\n",
               gs->players[1].boss_hp, BOSS_HP);
    }

    printf("\n  Appuyez sur " YELLOW "Entrée" RESET " pour continuer...\n");
    fflush(stdout);
    while (getchar() != '\n');
}
