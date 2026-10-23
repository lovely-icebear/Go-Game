#include "board.h"

Board::Board(int s) : size(s), turn(Turn::peopleA), grid(s, std::vector<Piece>(s, Piece::Empty)) {}

int Board::getSize() const {
    return size;
}

Piece Board::at(int r, int c) const {
    return grid[r][c];
}

bool Board::notValidMove(int r, int c) const {
    if (grid[r][c] != Piece::Empty) return true;
    return false;
}

void Board::makeMove(int r, int c) {
    if (notValidMove(r, c)) return;
    if (turn == Turn::peopleA) {
        grid[r][c] = Piece::White;
        turn = Turn::peopleB;
    } else {
        grid[r][c] = Piece::Black;
        turn = Turn::peopleA;
    }
}