# ⚽ Babyfoot Miniature

Jeu de babyfoot (type Pong) qui se joue directement dans le terminal, écrit en **C** sans aucune bibliothèque graphique : affichage en caractères colorés, saisie clavier en temps réel et intelligence artificielle pour le mode boss.

> C99 · termios · séquences ANSI · Makefile · GCC

---

## 🎮 Modes de jeu
- **2 joueurs en local** sur le même clavier, premier à 5 points
- **Affronter le BOSS** : une IA suit la balle la plus proche, le joueur doit lui faire perdre ses 10 points de vie

## 🗺️ Terrains
| Terrain | Particularité |
|---|---|
| **Classique** | Terrain standard |
| **Pentagone** | 5 obstacles disposés en pentagone au centre |
| **Chaos** | Murs placés aléatoirement, détruits quand la balle les touche |
| **Boss** | Deux murs destructibles, réservé au mode boss |

## ⚡ Compétences spéciales
Chaque joueur choisit une compétence au début de la partie. Elle se recharge ensuite en 6 secondes.

| Compétence | Effet |
|---|---|
| **Vitesse** | Accélère toutes les balles |
| **Multiball** | Ajoute une balle (jusqu'à 5 en même temps) |
| **Bouclier** | Protège le but pendant 3 secondes |
| **Freeze** | Bloque l'adversaire pendant 2 secondes |

Des bonus aléatoires peuvent aussi apparaître quand la balle touche une raquette : accélération ou balle supplémentaire.

## ⌨️ Commandes
| Action | Joueur 1 | Joueur 2 |
|---|---|---|
| Monter | `W` | `I` |
| Descendre | `S` | `K` |
| Compétence | `E` | `O` |

`P` : pause · `Q` : quitter

## 🛠️ Compilation et lancement
Fonctionne sous Linux et macOS.

```bash
make        # compile le jeu
make run    # compile et lance le jeu
make clean  # supprime l'exécutable
```

## 🧩 Fonctionnement technique
- **Boucle de jeu à environ 30 images par seconde** : lecture du clavier, déplacement des balles, collisions, affichage
- **Terminal en mode brut** avec `termios` et lecture non bloquante du clavier : le jeu continue sans attendre l'appui sur une touche
- **Affichage** dans une grille de caractères redessinée à chaque image, avec les couleurs ANSI
- **Physique** : rebonds sur les bords, les raquettes et les obstacles, gestion de plusieurs balles en même temps
- **IA du boss** : elle repère la balle la plus proche de son but et déplace sa raquette vers elle, et accélère toutes les 30 secondes
- Compilation avec `-Wall -Wextra`, sans aucun avertissement

## 🗂️ Structure
```
├── include/game.h   Structures (balle, joueur, état du jeu) et prototypes
├── src/main.c       Menu principal et boucle de jeu
├── src/init.c       Initialisation de la partie et des terrains
├── src/input.c      Mode brut du terminal et lecture du clavier
├── src/physics.c    Déplacement des balles, collisions, IA du boss
├── src/skills.c     Compétences spéciales et temps de recharge
├── src/render.c     Affichage du terrain et du score
├── src/menu.c       Menus de choix du mode, du terrain et des compétences
└── Makefile
```

---
👤 **Amine Aouici** — [CV en ligne](https://amine11171.github.io/cv/) · [GitHub](https://github.com/Amine11171)
