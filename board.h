#pragma once
#include <vector>

enum class Piece { Empty = 0, Black = 1, White = 2 };
enum class Turn { peopleA = 1, peopleB = 2 };

struct Point { int r, c; };

class Board {
public:
    explicit Board(int size = 9);

    int  getSize() const;
    Piece at(int r, int c) const;
    void colorBoard(int r, int c, int color); 
    void makeMove(int r, int c);
    bool notValidMove(int r, int c) const;
private:
    int size;
    Turn turn;
    std::vector<std::vector<Piece>> grid;
};