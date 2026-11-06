#include "game.h"
 
Game::Game(int boardSize) : boardSize(boardSize), board(boardSize) {}
 
bool Game::play(int r, int c) {
    Board current = board;                       
    if (!board.makeMove(r, c)) return false;   
 
    undoStack.push(current);                     
    while (!redoStack.empty()) redoStack.pop(); // new history from this move
    return true;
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
 
