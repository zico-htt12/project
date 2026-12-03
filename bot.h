#ifndef BOT_H
#define BOT_H

#include "game.h"

void botMove(Game *game, int *y1, int *x1, int *y2, int *x2);

int countSides(const Game *game, int y, int x);

#endif