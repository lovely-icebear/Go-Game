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
    if (board.isGameOver() != -1 || board.isRemovingDead()) return;
    while (!redoStack.empty()) redoStack.pop(); 
    undoStack.push(board);   
    record(-1, -1);
    board.pass();
}

void Game::resign() {
    board.resign();
}

bool Game::toggleDeadGroup(int r, int c) {
    return board.toggleDeadGroup(r, c);
}

void Game::confirmDeadRemoval() {
    board.confirmDeadRemoval();
}

MoveResult Game::play(int r, int c) {
    Game::noticeRemainTime = Game::noticeTime * 60;
    if (board.isGameOver() != -1 || board.isRemovingDead()) return Game::lastMoveState = MoveResult::Occupied;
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
    if (board.isGameOver() != -1 || board.isRemovingDead()) return false;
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
    return true;
}

bool Game::redo() {
    if (whitePlayer.type == PlayerType::AI && board.getTurn() == Turn::Black) { 
        if (!singleRedo()) return false;
        if (!singleRedo()) return false;
    } else return singleRedo();
    return true;
}

static std::string configToString(const PlayerConfig& p) {
    std::string type = (p.type == PlayerType::AI) ? "AI" : "Human";
    std::string level = (p.difficulty == AIDifficulty::Easy) ? "Easy"
                      : (p.difficulty == AIDifficulty::Medium) ? "Medium" : "Hard";
    return type + " " + level;
}
 
bool Game::saveToFile(const std::string& path) {
    if (board.isRemovingDead()) return false;
    std::string tmp = path + ".tmp";              // save to a temp file
    {
        std::ofstream out(tmp);
        if (!out) return false;
        out << "GOSAVE 1\n";                                         
        out << "SIZE " << boardSize << "\n";
        out << "BLACK " << configToString(blackPlayer) << "\n";     
        out << "WHITE " << configToString(whitePlayer) << "\n";      
        out << "MOVES " << move.size() << "\n";
        for (const Cell& m : move) {
            if (m.row == -1) out << "PASS\n";
            else             out << m.row << " " << m.col << "\n";
        }
        out << "CURRENT " << currentMove << "\n";
        if (!out) return false;
    }
    std::remove(path.c_str());
    return std::rename(tmp.c_str(), path.c_str()) == 0; // rename the file
}

/* LOAD FILE */
static bool parseInt(const std::string& s, int& out) { // change string to number carefully
    if (s.empty() || s.size() > 7) return false;
    size_t i = 0;
    bool negative = false;
    if (s[0] == '-') { negative = true; i = 1; }
    if (i == s.size()) return false;                
    int value = 0;
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;  
        value = value * 10 + (s[i] - '0');
    }
    out = negative ? -value : value;
    return true;
}

static std::vector<std::string> splitWords(const std::string& line) {
    std::vector<std::string> words;
    std::string w;
    for (char ch : line) {
        if (ch == ' ' || ch == '\t' || ch == '\r') {   
            if (!w.empty()) { words.push_back(w); w.clear(); }
        } else w += ch;
    }
    if (!w.empty()) words.push_back(w);
    return words;
}

static bool nextLine(std::ifstream& in, std::vector<std::string>& words) {
    std::string line;
    while (std::getline(in, line)) {
        words = splitWords(line);
        if (!words.empty()) return true;
    }
    return false;
}

static bool readKeyValue(std::ifstream& in, const std::string& key, int& value) {
    std::vector<std::string> w;
    return nextLine(in, w) && w.size() == 2 && w[0] == key && parseInt(w[1], value);
}

static bool readPlayer(std::ifstream& in, const std::string& key, PlayerConfig& p) {
    std::vector<std::string> w;
    if (!nextLine(in, w) || w.size() != 3 || w[0] != key) return false;

    if (w[1] == "Human")   p.type = PlayerType::Human;
    else if (w[1] == "AI") p.type = PlayerType::AI;
    else return false;

    if (w[2] == "Easy")        p.difficulty = AIDifficulty::Easy;
    else if (w[2] == "Medium") p.difficulty = AIDifficulty::Medium;
    else if (w[2] == "Hard")   p.difficulty = AIDifficulty::Hard;
    else return false;
    return true;
}

bool Game::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;                                  
    int version, size, count, cur;
    if (!readKeyValue(in, "GOSAVE", version) || (version != 1)) return false;
    if (!readKeyValue(in, "SIZE", size) || size < 2 || size > 19) return false;

    PlayerConfig black, white;
    if (!readPlayer(in, "BLACK", black)) return false;
    if (!readPlayer(in, "WHITE", white)) return false;
    if (!readKeyValue(in, "MOVES", count) || count < 0 || count > 10000) return false;

    std::vector<Cell> list;
    std::vector<std::string> w;
    for (int i = 0; i < count; i++) {
        if (!nextLine(in, w)) return false;                  
        if (w.size() == 1 && w[0] == "PASS") {
            list.push_back({-1, -1});
        } else {
            int r, c;
            if (w.size() != 2 || !parseInt(w[0], r) || !parseInt(w[1], c)) return false;
            if (r < 0 || c < 0 || r >= size || c >= size) return false;   
            list.push_back({r, c});
        }
    }
    if (!readKeyValue(in, "CURRENT", cur) || cur < 0 || cur > count) return false;
    if (nextLine(in, w)) return false;                       

    Game g(size);
    for (const Cell& m : list) {
        if (m.row == -1) {
            if (g.board.isGameOver() != -1 || g.board.isRemovingDead()) return false;
            g.pass();
        } else if (g.play(m.row, m.col) != MoveResult::Success) {
            return false;                                   
        }
    }
    for (int i = 0; i < count - cur; i++) g.undo();          

    g.blackPlayer = black;                                   
    g.whitePlayer = white;
    g.lastMoveState = MoveResult::Success;                  
    g.noticeRemainTime = 0;

    *this = g;
    return true;
}
/* END LOAD FILE */

void Game::reset() {
    board = Board(boardSize);
    while (!undoStack.empty()) undoStack.pop();
    while (!redoStack.empty()) redoStack.pop();
    lastMoveState = MoveResult::Success;
    noticeRemainTime = 0;
    move.clear();
    currentMove = 0;                                     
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
