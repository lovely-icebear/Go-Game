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

    MoveResult play(int r, int c);   
    MoveResult easyAI();
    MoveResult aiMove();
    bool undo();               // return true if can roll back one move
    bool redo();               // return true if can go up one move
    void reset();              // new board
    void pass();
    void resign();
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
    void record(int r, int c);  
    bool isAITurn() const;
    bool singleUndo();
    bool singleRedo();
    std::stack<Board> undoStack;   
    std::stack<Board> redoStack;  
    std::vector<Cell> move;
    int currentMove;
};


