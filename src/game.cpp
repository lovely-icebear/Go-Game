#include "game.h"
#include "AI.h"
 
Game::Game(int boardSize) : boardSize(boardSize) {}

MoveResult Game::play(int r, int c) {
    Game::noticeRemainTime = Game::noticeTime * 60;
    MoveResult result = board.checkMove(r, c);             
    if (result != MoveResult::Success) return Game::lastMoveState = result;   
    undoStack.push(board);        
    board.makeMove(r, c);             
    while (!redoStack.empty()) redoStack.pop(); // new history from this move
    return Game::lastMoveState = MoveResult::Success;
}

MoveResult easyAI() {
    Cell move =  chooseEasyMove();
    if (move.row == -1) pass();
    undoStack.push(board);
    board.makeMove(move.row, move.col);
    while (!redoStack.empty()) redoStack.pop(); 
    return Game::lastMoveState = MoveResult::Success;
}
 
bool Game::undo() {
    if (undoStack.empty()) return false;
    redoStack.push(board);                      // for making redo
    board = undoStack.top();                    
    undoStack.pop();
    return true;
}
 
bool Game::redo() {
    if (redoStack.empty()) return false;
    undoStack.push(board);                      
    board = redoStack.top();                   
    redoStack.pop();
    return true;
}
 
void Game::reset() {
    board = Board(boardSize);
    while (!undoStack.empty()) undoStack.pop();
    while (!redoStack.empty()) redoStack.pop();
    lastMoveState = MoveResult::Success;
    noticeRemainTime = 0;
}
 
const Board& Game::getBoard() const { return board; }
 