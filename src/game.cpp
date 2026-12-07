#include "game.h"
#include "AI.h"
#include <fstream>     
#include <cstdio>  

// Initialise members in declaration order (avoids -Wreorder).
Game::Game(int boardSize) : captureNotification(), boardSize(boardSize), board(boardSize), currentMove(0) {}   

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

// Resign is recorded in the history (as {-2,-2}) so it can be undone and saved.
void Game::resign() {
    if (board.isGameOver() != -1) return;
    while (!redoStack.empty()) redoStack.pop();
    undoStack.push(board);
    record(-2, -2);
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

bool Game::isAIColorToMove() const {
    return currentConfig(board, blackPlayer, whitePlayer).type == PlayerType::AI;
}

bool Game::isAITurn() const {
    if (board.isGameOver() != -1) return false;
    return isAIColorToMove();
}

AIDifficulty Game::currentDifficulty() const {
    return currentConfig(board, blackPlayer, whitePlayer).difficulty;
}

int Game::getCurrentMove() const {
    return currentMove;
}

// Pure computation: only reads the board, so it can run on a worker thread
// (as long as that thread owns the AI object it uses).
Cell Game::computeAIMove(AI& ai, const Board& board, AIDifficulty level) {
    switch (level) {
        case AIDifficulty::Easy:   return ai.chooseEasyMove(board);
        case AIDifficulty::Medium: return ai.chooseMediumMove(board);
        case AIDifficulty::Hard:   return ai.chooseHardMove(board);
    }
    return {-1, -1};
}

MoveResult Game::applyAIMove(Cell position) {
    if (!isAITurn()) return lastMoveState = MoveResult::Occupied;
    if (position.row == -1) {
        pass();
        return lastMoveState = MoveResult::Success;
    }
    return play(position.row, position.col);
}

MoveResult Game::aiMove() {
    if (!isAITurn()) return lastMoveState = MoveResult::Occupied;
    return applyAIMove(computeAIMove(ai, board, currentDifficulty()));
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

// In PvAI keep stepping back until it is a human's turn again, so the AI does not
// immediately replay. Returns true if at least one move was undone.
bool Game::undo() {
    if (!singleUndo()) return false;
    if (isAIColorToMove() && !undoStack.empty()) singleUndo();
    return true;
}
 
bool Game::singleRedo() {
    if (redoStack.empty()) return false;
    undoStack.push(board);                      
    board = redoStack.top();                   
    redoStack.pop();
    currentMove++;
    stopMarking();
    // redo of the final pass -> mark dead stones again (not after a resignation)
    if (board.isGameOver() != -1 && !board.hasResigned()) startMarking();
    return true;
}

// Mirror of undo(): replay the AI's answer too, if it is in the redo history.
bool Game::redo() {
    if (!singleRedo()) return false;
    if (board.isGameOver() == -1 && isAIColorToMove() && !redoStack.empty()) singleRedo();
    return true;
}

static std::string configToString(const PlayerConfig& player) {
    const char* type = player.type == PlayerType::Human ? "Human" : "AI";
    const char* difficulty = "Easy";
    switch (player.difficulty) {
        case AIDifficulty::Easy: difficulty = "Easy"; break;
        case AIDifficulty::Medium: difficulty = "Medium"; break;
        case AIDifficulty::Hard: difficulty = "Hard"; break;
    }
    return std::string(type) + " " + difficulty;
}

bool Game::saveToFile(const std::string& path) {
    if (isMarkingDead()) return false;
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
            if (m.row == -1)      out << "PASS\n";
            else if (m.row == -2) out << "RESIGN\n";
            else                  out << m.row << " " << m.col << "\n";
        }
        out << "CURRENT " << currentMove << "\n";
        if (!out) { out.close(); std::remove(tmp.c_str()); return false; }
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

    std::vector<std::string> w;
    // Header: "GOSAVE 1"
    if (!nextLine(in, w) || w.size() != 2 || w[0] != "GOSAVE" || w[1] != "1") return false;

    int size, count, cur;
    if (!readKeyValue(in, "SIZE", size)) return false;
    if (size != 9 && size != 13 && size != 19) return false;

    PlayerConfig black, white;
    if (!readPlayer(in, "BLACK", black)) return false;
    if (!readPlayer(in, "WHITE", white)) return false;

    if (!readKeyValue(in, "MOVES", count)) return false;
    if (count < 0 || count > size * size * 4) return false;

    // Replay with both sides Human so nothing depends on the AI settings.
    Game g(size);
    for (int i = 0; i < count; i++) {
        if (!nextLine(in, w)) return false;
        if (w.size() == 1 && w[0] == "PASS") {
            if (g.board.isGameOver() != -1) return false;
            g.pass();
        } else if (w.size() == 1 && w[0] == "RESIGN") {
            if (g.board.isGameOver() != -1) return false;
            g.resign();
        } else {
            int r, c;
            if (w.size() != 2 || !parseInt(w[0], r) || !parseInt(w[1], c)) return false;
            if (g.play(r, c) != MoveResult::Success) return false;
        }
    }

    if (!readKeyValue(in, "CURRENT", cur)) return false;
    if (cur < 0 || cur > count) return false;

    // Step back one move at a time; undo() would skip 2 moves in PvAI.
    for (int i = 0; i < count - cur; i++)
        if (!g.singleUndo()) return false;

    g.blackPlayer = black;
    g.whitePlayer = white;
    g.lastMoveState = MoveResult::Success;
    g.noticeRemainTime = 0;
    // Sync capture counters so no "captures N stones" notice pops up after loading.
    g.captureNotification = CaptureNotification();
    g.captureNotification.blackCaptured = g.board.blackCaptured;
    g.captureNotification.whiteCaptured = g.board.whiteCaptured;
    g.stopMarking();
    if (g.board.isGameOver() != -1 && !g.board.hasResigned()) g.startMarking();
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
    stopMarking();                                      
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
