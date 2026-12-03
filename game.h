#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>

#define ROWS 9
#define COLS 11
#define TOTAL_BOXES 20

typedef struct {
    char grid[ROWS][COLS];
    int score1;
    int score2;
    char player;
} Game;


void initialisation(Game *game);
void printGrid(const Game *game);
int play(Game *game, int y1, int x1, int y2, int x2);
int checkSquare(Game *game, int y, int x);
#endif
