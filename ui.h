#ifndef UI_H
#define UI_H

#include "game.h"

void stui(int keyb, int goal, int tm, int reloading);
void minimap(Enemy enemy[]);
void mouseShow(int show);
void mousePos(int* x, int* y);

#endif
