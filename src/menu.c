#include "../include/game.h"

int show_menu(void)
{
    clear_screen();
    printf("\n");
    printf(BOLD CYAN
"  ╔══════════════════════════════════════════════════════╗\n"
"  ║                                                      ║\n"
"  ║   ██████╗  █████╗ ██████╗ ██╗   ██╗███████╗ ██████╗ ║\n"
"  ║   ██╔══██╗██╔══██╗██╔══██╗╚██╗ ██╔╝██╔════╝██╔═══██╗║\n"
"  ║   ██████╔╝███████║██████╔╝ ╚████╔╝ █████╗  ██║   ██║║\n"
"  ║   ██╔══██╗██╔══██║██╔══██╗  ╚██╔╝  ██╔══╝  ██║   ██║║\n"
"  ║   ██████╔╝██║  ██║██████╔╝   ██║   ██║     ╚██████╔╝║\n"
"  ║   ╚═════╝ ╚═╝  ╚═╝╚═════╝    ╚═╝   ╚═╝      ╚═════╝ ║\n"
"  ║                  MINIATURE  v1.0                     ║\n"
"  ╚══════════════════════════════════════════════════════╝\n"
RESET);
    printf("\n");
    printf(YELLOW "  ┌─────────────────────────────┐\n" RESET);
    printf(YELLOW "  │  " RESET WHITE "1. " GREEN "Jouer (2 joueurs locaux)"  RESET YELLOW "  │\n" RESET);
    printf(YELLOW "  │  " RESET WHITE "2. " MAGENTA "Affronter le BOSS (IA)"  RESET YELLOW "  │\n" RESET);
    printf(YELLOW "  │  " RESET WHITE "3. " RED    "Quitter"                   RESET YELLOW "              │\n" RESET);
    printf(YELLOW "  └─────────────────────────────┘\n" RESET);
    printf("\n  Votre choix : ");
    fflush(stdout);

    int c = getchar();
    while (getchar() != '\n');
    return c - '0';
}

//Choix du terrain
TerrainType choose_terrain(void)
{
    clear_screen();
    printf("\n" BOLD CYAN "  ══ CHOIX DU TERRAIN ══\n\n" RESET);
    printf(WHITE "  1. " RESET GREEN  "Classique   " RESET "– Terrain standard 2D\n");
    printf(WHITE "  2. " RESET YELLOW "Pentagone   " RESET "– 5 barres, géométrie spéciale\n");
    printf(WHITE "  3. " RESET RED    "Chaos       " RESET "– Murs aléatoires destructibles\n");
    printf("\n  Votre choix : ");
    fflush(stdout);

    int c = getchar();
    while (getchar() != '\n');
    switch (c) {
        case '2': return TERRAIN_PENTAGON;
        case '3': return TERRAIN_CHAOS;
        default:  return TERRAIN_CLASSIC;
    }
}

//Choix de la compétence
void choose_player_skill(Player *p, int idx)
{
    printf("\n" BOLD WHITE "  Joueur %d – Choisissez votre compétence spéciale :\n\n" RESET, idx+1);
    printf(WHITE "  1. " RESET CYAN    "VITESSE    " RESET "– Accélère la balle pendant 3s\n");
    printf(WHITE "  2. " RESET MAGENTA "MULTIBALL  " RESET "– Ajoute une balle supplémentaire\n");
    printf(WHITE "  3. " RESET GREEN   "BOUCLIER   " RESET "– Protège votre but 3s\n");
    printf(WHITE "  4. " RESET YELLOW  "FREEZE     " RESET "– Gèle l'adversaire 2s\n");
    printf("\n  Votre choix : ");
    fflush(stdout);

    int c = getchar();
    while (getchar() != '\n');
    switch (c) {
        case '1': p->skill = SKILL_SPEED;     break;
        case '2': p->skill = SKILL_MULTIBALL; break;
        case '3': p->skill = SKILL_SHIELD;    break;
        case '4': p->skill = SKILL_FREEZE;    break;
        default:  p->skill = SKILL_SPEED;     break;
    }
    p->skill_ready = 1;
    p->skill_cd    = 0;
}
