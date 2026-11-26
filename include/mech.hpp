#pragma once

#include <vector>
#include<string>
#include<unordered_map>

inline std::unordered_map<int, std::vector<std::pair<std::string,int>>> maps;
inline int cycle_detected=0;
class GameOfLife{
private:
    std::vector<std::vector<std::vector<char>>> states;
    int Rows;
    int Cols;

    int is_filled(int i,int j);
    int countNeigh(int i,int j);
    

public:
    int getRow() const;
    int getCol() const;
    char getChar(int x, int y) const;
    std::vector<std::vector<std::vector<char>>> get_states() const;
    int get_step() const;
    GameOfLife(int rows, int cols);
    void toggleCell(int i,int j);
    void generate_next();
    int generate_prev();
    int hash_fn(const std::vector<std::vector<char>>& grid, int gen);
    void resetHistory();
};
