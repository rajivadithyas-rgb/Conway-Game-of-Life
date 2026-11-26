#include "mech.hpp"

char empty = ' ';
char filled = '0';


char GameOfLife::getChar(int x,int y) const{
    // if(x < Rows && y < Cols && x>=0 && y>=0) return states.back()[x%Rows][y%Cols];
    // else return empty;
    return states.back()[((x % Rows) + Rows) % Rows][((y % Cols) + Cols) % Cols];
}
int GameOfLife::getRow() const{return Rows;}
int GameOfLife::getCol() const{return Cols;}
std::vector<std::vector<std::vector<char>>>  GameOfLife::get_states() const{return states;}
int GameOfLife::get_step() const{return states.size()-1;}
int GameOfLife::is_filled(int i, int j) {
    return getChar(i, j) == filled;
}

int GameOfLife::countNeigh(int i,int j){
    return is_filled(i-1,j-1) + is_filled(i,j-1) + is_filled(i+1,j-1) + is_filled(i+1,j) + is_filled(i+1,j+1) + is_filled(i,j+1) + is_filled(i-1,j+1) + is_filled(i-1,j) ;
}

GameOfLife::GameOfLife(int rows, int cols)
    : states(1, std::vector<std::vector<char>>(rows, std::vector<char>(cols, empty))),
      Rows(rows),
      Cols(cols)
{
}

void GameOfLife::toggleCell(int rows,int cols){
    if(getChar(rows,cols) == empty) states.back()[rows][cols] = filled;
    else states.back()[rows][cols] = empty;
}

void GameOfLife::generate_next(){
    int step = states.size();
    step++;
    std::vector<std::vector<char>> next(Rows, std::vector<char>(Cols, empty));
    for(int i=0;i<Rows;i++){
        for(int j=0;j<Cols;j++){
            int x = countNeigh(i,j);
            if(getChar(i,j) == filled){
                if(x < 2) next[i][j] = empty;
                else if(x==2 || x==3) next[i][j] = filled;
                else next[i][j] = empty;
            }
            else{
                if(x == 3) next[i][j] = filled;
                else next[i][j] = empty;
            }
        }
    }
    int prev = hash_fn(next,step);
    if(cycle_detected == 0 && prev != -1){
        cycle_detected = prev;
    }
    states.push_back(next);
}

int GameOfLife::generate_prev(){
    if(states.size() > 1){states.pop_back(); return 1;}
    else return 0;
}

int GameOfLife::hash_fn(const std::vector<std::vector<char>>& grid, int gen){
    std::string s;
    int x=0;
    int r=grid.size(),c=grid[0].size();
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            s += grid[i][j];
            x+= (grid[i][j] == filled);
        }
    }

    auto it = maps.find(x);
    if(it != maps.end()){
        for(auto& entry : it->second){
            if(entry.first == s) return gen-entry.second;   // true repeat, not a collision
        }
    }
    maps[x].push_back({s, gen});                         // new grid (or a collision): record it
    return -1;
}

void GameOfLife::resetHistory(){
    std::vector<std::vector<char>> g = states.back();
    states.clear();
    states.push_back(g);
    maps.clear();
    cycle_detected = 0;
    hash_fn(g, 0);
}
