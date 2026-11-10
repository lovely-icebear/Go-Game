#include "game.h"
 
Game::Game(int boardSize) : boardSize(boardSize), board(boardSize) {}
 
MoveResult Game::play(int r, int c) {
    MoveResult result = board.checkMove(r, c);             
    if (result != MoveResult::Success) return result;   
    undoStack.push(board);        
    board.makeMove(r, c);             
    while (!redoStack.empty()) redoStack.pop(); // new history from this move
    return MoveResult::Success;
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
}
 
const Board& Game::getBoard() const { return board; }
 