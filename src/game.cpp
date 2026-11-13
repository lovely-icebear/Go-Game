#include "game.h"
 
Game::Game(int boardSize) : boardSize(boardSize) {}

MoveResult Game::play(int r, int c) {
    MoveResult result = board.checkMove(r, c);             
    if (result != MoveResult::Success) return result;   
    undoStack.push(board);        
    board.makeMove(r, c);             
    while (!redoStack.empty()) redoStack.pop(); // new history from this move
<<<<<<< Updated upstream
    return MoveResult::Success;
=======
    return Game::lastMoveState = MoveResult::Success;
}

MoveResult Game::easyAI() {
    Cell move = ai.chooseEasyMove(board);        
    if (move.row == -1) {                       
        board.pass();
        return lastMoveState = MoveResult::Success;
    }
    return play(move.row, move.col);            
>>>>>>> Stashed changes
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
 