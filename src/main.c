#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include "../include/game.h"

static void game_loop(GameState *gs)
{
    set_raw_mode(1);
    clear_screen();

    render(gs);

    while (gs->running) {
        handle_input(gs);

        if (!gs->paused) {
            update_boss_ai(gs);
            update_balls(gs);
            check_collisions(gs);
            update_skill_cooldowns(gs);
            gs->frame++;
            if (gs->frame % 900 == 0) gs->level++;
        }

        render(gs);

        nanosleep(&(struct timespec){0, 33000000L}, NULL);
    }

    set_raw_mode(0);
}

static int determine_winner(const GameState *gs)
{
    if (!gs->running) {
        if (gs->players[1].is_boss && gs->players[1].boss_hp <= 0)
            return 0;
        if (gs->players[0].score >= WIN_SCORE) return 0;
        if (gs->players[1].score >= WIN_SCORE) return 1;
        if (gs->players[0].score > gs->players[1].score) return 0;
        if (gs->players[1].score > gs->players[0].score) return 1;
        return -1;
    }
    return -1;
}

int main(void)
{
    int again = 1;

    while (again) {
        int choice = show_menu();
        if (choice == 3 || choice == 0) break;

        TerrainType terrain = TERRAIN_CLASSIC;
        int vs_boss = 0;

        if (choice == 1) {
            terrain = choose_terrain();
            vs_boss = 0;
        } else if (choice == 2) {
            terrain = TERRAIN_BOSS;
            vs_boss = 1;
        }

        GameState gs;
        init_game(&gs, terrain, vs_boss);

        game_loop(&gs);

        int winner = determine_winner(&gs);
        render_game_over(&gs, winner);

        clear_screen();
        printf("\n  " BOLD "Rejouer ? (o/n) : " RESET);
        fflush(stdout);
        int c = getchar();
        while (getchar() != '\n');
        if (c != 'o' && c != 'O') again = 0;
    }

    clear_screen();
    printf(BOLD CYAN "\n  Merci d'avoir joué à Babyfoot Miniature !\n\n" RESET);
    return 0;
}
