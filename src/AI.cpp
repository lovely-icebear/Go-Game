#pragma once
#include "AI.h"
#include <vector>

AI::AI() : rng(std::random_device{}()) {}

bool AI::isOwnEye(const Board& board, int r, int c) const {
    Piece me = (board.getTurn() == Turn::Black) ? Piece::Black : Piece::White;
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};

    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= board.getSize() || nc < 0 || nc >= board.getSize()) continue;  
        if (board.at(nr, nc) != me) return false;
    }
    return true;
}

Cell AI::chooseEasyMove(const Board& board) { // return {-1, -1} means pass
    if (board.getPass() == 1) return {-1, -1};

    int size = board.getSize();

    int stones = 0;
    for (int r = 0; r < size; r++)
        for (int c = 0; c < size; c++)
            if (board.at(r, c) != Piece::Empty) stones++;
    if (stones * 4 > size * size * 3) return {-1, -1};

    std::vector<Cell> moves;
    for (int r = 0; r < size; r++)
        for (int c = 0; c < size; c++)
            if (board.checkMove(r, c) == MoveResult::Success && !isOwnEye(board, r, c))
                moves.push_back({r, c});

    if (moves.empty()) return {-1, -1};

    std::uniform_int_distribution<int> pick(0, (int)moves.size() - 1);
    return moves[pick(rng)];
}

Cell AI::chooseMediumMove(const Board& board) { // return {-1, -1} means pass
    return chooseEasyMove(board);
}

Cell AI::chooseHardMove(const Board& board) { // return {-1, -1} means pass
    return chooseEasyMove(board);
}

static Piece colorToMove(const Board& board) {
    return board.getTurn() == Turn::Black ? Piece::Black : Piece::White;
}

double AI::evaluate(const Board& board) const {
    Player mine  = (me == Piece::Black) ? Player::A : Player::B;
    Player enemy = (me == Piece::Black) ? Player::B : Player::A;
    return board.getScore(mine) - board.getScore(enemy);
}
