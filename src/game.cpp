#include "game.h"
#include "AI.h"
#include <fstream>     
#include <cstdio>  

Game::Game(int boardSize) : boardSize(boardSize), board(boardSize), currentMove(0), captureNotification() {}   

void Game::record(int r, int c) {
    move.resize(currentMove);
    move.push_back({r, c});
    currentMove++;
}

void Game::pass() {
    if (board.isGameOver() != -1) return;                 
    while (!redoStack.empty()) redoStack.pop(); 
    undoStack.push(board);   
    record(-1, -1);
    board.pass();
    if (board.isGameOver() != -1) startMarking();      // THEM: het van -> sang pha chon quan chet
}

void Game::resign() {
    board.resign();
}

MoveResult Game::play(int r, int c) {
    Game::noticeRemainTime = Game::noticeTime * 60;
    if (board.isGameOver() != -1) return Game::lastMoveState = MoveResult::Occupied;   // SUA: van da ket thuc
    MoveResult result = board.checkMove(r, c);             
    if (result != MoveResult::Success) return Game::lastMoveState = result;   
    undoStack.push(board); 
    board.makeMove(r, c);    
    record(r, c);
    while (!redoStack.empty()) redoStack.pop(); // new history from this move
    return Game::lastMoveState = MoveResult::Success;
}

MoveResult Game::easyAI() {
    Cell position = ai.chooseEasyMove(board);        
    if (position.row == -1) {                       
        pass();
        return lastMoveState = MoveResult::Success;
    }
    return play(position.row, position.col);            
}

static const PlayerConfig& currentConfig(const Board& board, const PlayerConfig& black, const PlayerConfig& white) {
    return board.getTurn() == Turn::Black ? black : white;
}

bool Game::isAITurn() const {
    if (board.isGameOver() != -1) return false;
    return currentConfig(board, blackPlayer, whitePlayer).type == PlayerType::AI;
}

MoveResult Game::aiMove() {
    if (!isAITurn()) return lastMoveState = MoveResult::Occupied;
    AIDifficulty level = currentConfig(board, blackPlayer, whitePlayer).difficulty;

    Cell position;
    switch (level) {
        case AIDifficulty::Easy:
            position = ai.chooseEasyMove(board);
            break;
        case AIDifficulty::Medium:
            position = ai.chooseMediumMove(board);
            break;
        case AIDifficulty::Hard:
            position = ai.chooseHardMove(board);
            break;
    }

    if (position.row == -1) {
        pass();
        return lastMoveState = MoveResult::Success;
    }
    return play(position.row, position.col);
}
 
bool Game::singleUndo() {
    if (undoStack.empty()) return false;
    redoStack.push(board);                      // for making redo
    board = undoStack.top();                    
    undoStack.pop();
    currentMove--;
    stopMarking();                                      // THEM: quay lai van dang choi
    return true;
}

bool Game::undo() {
    if (whitePlayer.type == PlayerType::AI && board.getTurn() == Turn::Black) { 
        if (!singleUndo()) return false;
        if (!singleUndo()) return false;
    } else return singleUndo();
    return true;
}
 
bool Game::singleRedo() {
    if (redoStack.empty()) return false;
    undoStack.push(board);                      
    board = redoStack.top();                   
    redoStack.pop();
    currentMove++;
    stopMarking();
    if (board.isGameOver() != -1) startMarking();      // THEM: redo lai nuoc pass cuoi -> chon quan chet lai
    return true;
}

bool Game::redo() {
    if (whitePlayer.type == PlayerType::AI && board.getTurn() == Turn::Black) { 
        if (!singleRedo()) return false;
        if (!singleRedo()) return false;
    } else return singleRedo();
    return true;
}

bool Game::saveToFile(const std::string& path) {
    std::ofstream out(path);
    if (!out) return false;
    out << boardSize << "\n";
    out << (int)blackPlayer.type << " " << (int)blackPlayer.difficulty << "\n";
    out << (int)whitePlayer.type << " " << (int)whitePlayer.difficulty << "\n";
    out << move.size() << " " << currentMove << "\n";
    for (const Cell& m : move) out << m.row << " " << m.col << "\n";
    return (bool)out;
}

bool Game::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;

    int size, bType, bLevel, wType, wLevel, count, cur;
    if (!(in >> size >> bType >> bLevel >> wType >> wLevel >> count >> cur)) return false;

    Game g(size);
    for (int i = 0; i < count; i++) {
        int r, c;
        if (!(in >> r >> c)) return false;
        if (r == -1) g.pass();
        else if (g.play(r, c) != MoveResult::Success) return false;
    }
    for (int i = 0; i < count - cur; i++) g.undo();       

    g.blackPlayer = {(PlayerType)bType, (AIDifficulty)bLevel};
    g.whitePlayer = {(PlayerType)wType, (AIDifficulty)wLevel};
    g.lastMoveState = MoveResult::Success;
    g.noticeRemainTime = 0;
    g.stopMarking();                                    // THEM: file luu luc dang chon quan chet
    if (g.board.isGameOver() != -1) g.startMarking();
    *this = g;
    return true;
}

void Game::reset() {
    board = Board(boardSize);
    while (!undoStack.empty()) undoStack.pop();
    while (!redoStack.empty()) redoStack.pop();
    lastMoveState = MoveResult::Success;
    noticeRemainTime = 0;
    move.clear();
    currentMove = 0;                                     
    stopMarking();                                      // THEM
}
 
const Board& Game::getBoard() const { return board; }

CaptureNotification::CaptureNotification() {
    remainTime = 0;
    blackCaptured = 0;
    whiteCaptured = 0;
    type = 0;
    captured = 0;
}

void CaptureNotification::updateNotice(const Board & board) {
    if (blackCaptured < board.blackCaptured) {
        type = 1;
        captured = board.blackCaptured - blackCaptured;
        remainTime = T * FrameRate;
    } else if (whiteCaptured < board.whiteCaptured) {
        type = 0;
        captured = board.whiteCaptured - whiteCaptured;
        remainTime = T * FrameRate;
    }
    blackCaptured = board.blackCaptured;
    whiteCaptured = board.whiteCaptured;
}

void CaptureNotification::updateRemainTime() {
    if (remainTime > 0) {
        remainTime--;
    }
}

std::pair<int,int> CaptureNotification::getNotice() {
    if (remainTime > 0) {
        return std::make_pair(type, captured);
    }
    return std::make_pair(-1, 0);
}

bool Game::canUndo() {
    return !undoStack.empty();
}

bool Game::canRedo() {
    return !redoStack.empty();
}

void Game::startMarking() {
    int n = board.getSize();
    markingDead = true;
    dead.assign(n, std::vector<bool>(n, false));        
}

void Game::stopMarking() {
    markingDead = false;
    dead.clear();
}

bool Game::isMarkingDead() const {
    return markingDead;
}

void Game::toggleDead(int r, int c) {
    if (!markingDead) return;
    if (r < 0 || c < 0 || r >= board.getSize() || c >= board.getSize()) return;
    if (board.at(r, c) == Piece::Empty) return;

    bool newState = !dead[r][c];
    for (const Cell& p : board.getGroup(r, c)) dead[p.row][p.col] = newState;
}

bool Game::isDead(int r, int c) const {
    return markingDead && dead[r][c];
}

double Game::previewScore(Player p) const {
    Board copy = board;
    if (markingDead) {
        int n = board.getSize();
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++)
                if (dead[r][c]) copy.removeStone(r, c);
    }
    return copy.getScore(p);
}

void Game::confirmDead() {
    if (!markingDead) return;
    int n = board.getSize();
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            if (dead[r][c]) board.removeStone(r, c);
    stopMarking();
}
