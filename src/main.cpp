#include <iostream>
#include "mech.hpp"
#include "term.hpp"

int main() {
    int r, c;
    std::cout << "Dimensions of the grid (rows cols): ";
    std::cin >> r >> c;

    GameOfLife game(r, c);

    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    initialiseGrid(game); 
    game.resetHistory();
    timeout(100);
    while (true) {
        int pause=0;
        drawGrid(game, -1, -1,pause,0);
        int key = getch();
        if(key == 'p' || key == 'P'){
            pause=1;
            int st1 = 0;
            int c_row=0;
            int c_col=0;
            while(true){
                timeout(-1);
                drawGrid(game,c_row,c_col,pause,st1);
                int play = getch();
                if(play == 'N' || play == 'n'){
                    st1++;
                    game.generate_next();
                    drawGrid(game,c_row,c_col,pause,st1);
                }
                else if(play == 'v' || play == 'V'){
                    st1 += game.generate_prev();
                    drawGrid(game,c_row,c_col,pause,st1);
                }
                else if(play == 'p' || play == 'P') break;
                else if(play == 'q' || play == 'Q') {
                    key = 'Q';
                    break;
                }
                else{
                    if(play == KEY_UP    && c_row > 0)               c_row--;
                    if(play == KEY_DOWN  && c_row < game.getRow()-1) c_row++;
                    if(play == KEY_LEFT  && c_col > 0)               c_col--;
                    if(play == KEY_RIGHT && c_col < game.getCol()-1) c_col++;
                    if(play == '\n' || play == KEY_ENTER){
                        game.toggleCell(c_row, c_col);
                        game.resetHistory();
                        st1 = 0;
                    }
                }
            }
        }
        timeout(100);
        if (key == 'q' || key == 'Q') break;
        game.generate_next();
    }
    endwin();
}