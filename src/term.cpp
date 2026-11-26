#include "term.hpp"

void drawGrid(const GameOfLife& game, int cursorRow, int cursorCol,int pause, int st1) {
    clear();
    int r = game.getRow();
    int c = game.getCol();
    for (int row = 0; row < r; row++) {
        for (int col = 0; col < c; col++) {
            char cell = game.getChar(row, col);

            if (row == cursorRow && col == cursorCol) {
                attron(A_REVERSE);
                mvaddch(row, col, cell);
                attroff(A_REVERSE);
            } else {
                mvaddch(row, col, cell);
            }
        }
    }

    mvprintw(r + 1, 0,"Arrows: move | Enter: toggle cell | e: start | p: pause | q: Quit");
    if(game.get_step() == 0){
        refresh();
        return;
    }
    if(pause){
        mvprintw(r+2,0,"step: %d [PAUSED] | pause_step: %d", game.get_step(), st1);
    } 
    else{
        mvprintw(r+2,0,"step: %d [PLAY]", game.get_step());    
    }
    if(cycle_detected){
        mvprintw(r+3,0,"cycle detected | length = %d", cycle_detected);
    }
    refresh();
}

void initialiseGrid(GameOfLife& game) {
    timeout(-1);
    int row = 0;
    int col = 0;
    int r = game.getRow();
    int c = game.getCol();
    keypad(stdscr, TRUE);

    while (true) {
        drawGrid(game, row, col,0,0);

        int key = getch();

        switch (key) {
            case KEY_UP:
                if (row > 0) row--;
                break;

            case KEY_DOWN:
                if (row < r - 1) row++;
                break;

            case KEY_LEFT:
                if (col > 0) col--;
                break;

            case KEY_RIGHT:
                if (col < c - 1) col++;
                break;

            case '\n':
            case KEY_ENTER:
                game.toggleCell(row, col);
                break;

            case 'e':
            case 'E':
                return;
        }
    }
}