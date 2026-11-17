#pragma once
#include <random>
#include "board.h"

class AI {
public:
    AI();
    Cell chooseEasyMove(const Board& board);
private:
    std::mt19937 rng;
    bool isOwnEye(const Board& board, int r, int c) const;
};