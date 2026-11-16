#pragma once
#include "board.h"
#include "AI.h"
#include <stack>

enum class PlayerType {
    Human,
    AI
};

enum class AIDifficulty {
    Easy,
    Medium,
    Hard
};

struct PlayerConfig {
    PlayerType type = PlayerType::Human;
    AIDifficulty difficulty = AIDifficulty::Easy;
};

class Game {
public:
    explicit Game(int boardSize = 9);

    PlayerConfig whitePlayer;
    PlayerConfig blackPlayer;

    void pass() {
        board.pass();
    }
 
    void resign() {
        board.resign();
    }

    MoveResult play(int r, int c);   
    MoveResult easyAI();
    bool undo();               // return true if can roll back one move
    bool redo();               // return true if can go up one move
    void reset();              // new board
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
};


