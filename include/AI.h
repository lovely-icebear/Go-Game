#pragma once
#include <random>
#include "board.h"

class AI {
public:
    AI();
    Cell chooseEasyMove(const Board& board);
    Cell chooseMediumMove(const Board& board);
    Cell chooseHardMove(const Board& board);

private:
    std::mt19937 rng;
    Piece me;


    /* Minimax and AlphaBeta */
    Cell search(const Board& board, int depth, int width, bool alphaBeta, bool mistakes);
    double minimax(const Board& board, int depth, int width);
    double alphaBetaSearch(const Board& board, int depth, double alpha, double beta, int width);
    /* end Minimax and AlphaBeta */

    std::vector<Cell> candidates(const Board& board, int limit) const;  
    double quickScore(const Board& before, const Board& after, int r, int c) const;
    double evaluate(const Board& board) const;   
    bool isOwnEye(const Board& board, int r, int c) const;
};