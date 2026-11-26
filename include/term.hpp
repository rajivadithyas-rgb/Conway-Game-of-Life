#pragma once

#include "mech.hpp"
#include<ncurses.h>

void initialiseGrid(GameOfLife& game);
void drawGrid(const GameOfLife& game, int cursorRow, int cursorCol, int pause,int st1);