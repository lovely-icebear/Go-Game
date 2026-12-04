#pragma once
#include "board.h"
#include "AI.h"
#include <stack>
#include "constants.h"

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

struct CaptureNotification {
public:
    int remainTime;
    int blackCaptured;
    int whiteCaptured;
    bool type = 0;
    int captured = 0;

    CaptureNotification();
    void updateNotice(const Board & board);
    void updateRemainTime();
    std::pair<int,int> getNotice();

private: 
    int T = 3;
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
    bool toggleDeadGroup(int r, int c);
    void confirmDeadRemoval();
    bool saveToFile(const std::string &path); // save
    bool loadFromFile(const std::string &path); // load
    bool canUndo();
    bool canRedo();

    bool isMarkingDead() const;            
    void toggleDead(int r, int c);       
    bool isDead(int r, int c) const;     
    double previewScore(Player p) const;   
    void confirmDead();                    
    const Board& getBoard() const;
    MoveResult lastMoveState = MoveResult::Success;
    int noticeRemainTime = 0;
    CaptureNotification captureNotification;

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
    bool markingDead = false;                 
    std::vector<std::vector<bool>> dead;       
    void startMarking();                       
    void stopMarking();                      
};


