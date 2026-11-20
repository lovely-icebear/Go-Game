#pragma once
#include "board.h"
#include <random>
#include <vector>

class AI {
public:
    AI();
    Cell chooseEasyMove(const Board& board);
    Cell chooseMediumMove(const Board& board);
    Cell chooseHardMove(const Board& board);

private:
    std::mt19937 rng;
    Piece me;

    bool isOwnEye(const Board& board, int r, int c) const;
    double evaluate(const Board& board) const;
    std::vector<Cell> getCandidates(const Board& board, int limit) const;
    double minimax(const Board& board, int depth);
    double alphaBeta(const Board& board, int depth, double alpha, double beta);  
};
