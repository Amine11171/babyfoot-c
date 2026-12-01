#define _POSIX_C_SOURCE 200809L
#include "../include/game.h"

static struct termios orig_term;

void set_raw_mode(int enable)
{
    if (enable) {
        struct termios raw;
        tcgetattr(STDIN_FILENO, &orig_term);
        raw = orig_term;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN]  = 0;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        printf("\033[?25l");
    } else {
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_term);
        printf("\033[?25h");
        printf(RESET);
    }
}

int kbhit(void)
{
    int       oldf;
    int       ch;
    struct termios oldt, newt;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int getch_nb(void)
{
    int c = getchar();
    return c;
}

void handle_input(GameState *gs)
{
    if (!kbhit()) return;

    int c = getch_nb();
    if (c == EOF) return;

    if (c == 'p' || c == 'P') { gs->paused = !gs->paused; return; }
    if (c == 'q' || c == 'Q' || c == 27 ) {
        gs->running = 0;
        return;
    }

    if (gs->paused) return;

    float step = 1.0f;

    Player *p1 = &gs->players[0];
    if (!p1->frozen) {
        if (c == 'w' || c == 'W') {
            p1->y -= step;
            if (p1->y < 1) p1->y = 1;
        }
        if (c == 's' || c == 'S') {
            p1->y += step;
            if (p1->y + p1->bar_len > HEIGHT - 1)
                p1->y = HEIGHT - 1 - p1->bar_len;
        }
        if (c == 'e' || c == 'E') {
            extern void use_skill(GameState *, int);
            use_skill(gs, 0);
        }
    }

    Player *p2 = &gs->players[1];
    if (!p2->is_boss && !p2->frozen) {
        if (c == 'i' || c == 'I') {
            p2->y -= step;
            if (p2->y < 1) p2->y = 1;
        }
        if (c == 'k' || c == 'K') {
            p2->y += step;
            if (p2->y + p2->bar_len > HEIGHT - 1)
                p2->y = HEIGHT - 1 - p2->bar_len;
        }
        if (c == 'o' || c == 'O') {
            extern void use_skill(GameState *, int);
            use_skill(gs, 1);
        }
    }
}
