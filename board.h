// Board.h
#pragma once
#include <vector>

enum class Cell { Empty = 0, Black = 1, White = 2 };

struct Point { int r, c; };

enum class MoveResult {
    Ok,
    OutOfBoard,
    Occupied,
    Suicide,
    Ko,
    GameOver
};

class Board {
public:
    explicit Board(int size = 19);

    int  getSize() const;
    Cell at(int r, int c) const;
    bool inside(int r, int c) const;

    MoveResult tryPlace(int r, int c, Cell color);
    int  countLiberties(int r, int c) const;

private:
    int size;
    std::vector<std::vector<Cell>> grid;
};
