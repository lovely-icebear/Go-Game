#pragma once
#include "board.h"
#include "AI.h"
#include <stack>

class Game {
public:
    explicit Game(int boardSize = 9);

    MoveResult play(int r, int c);   
    MoveResult easyAI();
    bool undo();               // return true if can roll back one move
    bool redo();               // return true if can go up one move
    void reset();              // new board
    void pass();
    void resign();
    void record(int r, int c);
    bool saveToFile(const std::string &path); // save
    bool loadFromFile(const std::string &path); // load
    const Board& getBoard() const;
    MoveResult lastMoveState = MoveResult::Success;
    int noticeRemainTime = 0;

private:
    static constexpr int noticeTime = 3;
    int boardSize;
    Board board;
    AI ai;
    std::stack<Board> undoStack;   
    std::stack<Board> redoStack;  
    std::vector<Cell> move;
    int currentMove;
};


