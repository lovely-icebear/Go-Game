#include "game.h"
#include "AI.h"
#include <fstream>     
#include <cstdio>      

Game::Game(int boardSize) : boardSize(boardSize), currentMove(0) {}

void Game::record(int r, int c) {
    move.resize(currentMove);
    move.push_back({r, c});
    currentMove++;
}

void Game::pass() {
    while (!redoStack.empty()) redoStack.pop(); 
    undoStack.push(board);   
    record(-1, -1);
    board.pass();
}

void Game::resign() {
    board.resign();
}

MoveResult Game::play(int r, int c) {
    Game::noticeRemainTime = Game::noticeTime * 60;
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
 
bool Game::undo() {
    if (undoStack.empty()) return false;
    redoStack.push(board);                      // for making redo
    board = undoStack.top();                    
    undoStack.pop();
    currentMove--;
    return true;
}
 
bool Game::redo() {
    if (redoStack.empty()) return false;
    undoStack.push(board);                      
    board = redoStack.top();                   
    redoStack.pop();
    currentMove++;
    return true;
}
 
bool Game::saveToFile(const std::string& path) {
    std::string tmp = path + ".tmp";              // save to a temp file
    {
        std::ofstream out(tmp);
        if (!out) return false;
        out << "GOSAVE 1\n";
        out << "SIZE " << boardSize << "\n";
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

bool Game::loadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;                                  
    int version, size, count, cur;
    if (!readKeyValue(in, "GOSAVE", version) || version != 1) return false;
    if (!readKeyValue(in, "SIZE", size) || size < 2 || size > 19) return false;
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
            if (g.board.isGameOver() != -1) return false;    
            g.pass();
        } else if (g.play(m.row, m.col) != MoveResult::Success) {
            return false;                                   
        }
    }
    for (int i = 0; i < count - cur; i++) g.undo();          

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
    currentMove = -1;
}
 
const Board& Game::getBoard() const { return board; }
