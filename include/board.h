#pragma once
#include <vector>

enum class Player
{
    A = 0,
    B = 1
};
enum class Piece
{
    Empty = 0,
    Black = 1,
    White = 2
};
enum class Turn
{
    Black = 1,
    White = 2
};
enum MoveResult
{
    Occupied = 0,
    Suicide = 1,
    KO = 2,
    OutOfBounds = 3,
    Success = 4
};
struct Cell
{
    int row, col;
};

class Board
{
public:
    explicit Board(int size = 9);

    int getSize() const;
    Piece at(int r, int c) const;
    MoveResult checkMove(int r, int c) const;
    void makeMove(int r, int c);
    double getScore(Player player) const;
    Turn getTurn() const;
    Cell getLastMove() const;
    void resign();
    void pass();
    int isGameOver() const;
    int getPass() const;
    bool isRemovingDead() const;
    bool isDead(int r, int c) const;
    bool toggleDeadGroup(int r, int c);
    void confirmDeadRemoval();
    int getTerritory(Piece playerPiece) const;
    int getPiece(Piece playerPiece) const;
    std::vector<Cell> getGroup(int r, int c) const;
    int countLiberties(const std::vector<Cell> &group) const;
    void removeStone(int r, int c);   // THEM: nhac 1 quan ra (bo quan chet cuoi van)
    int  blackCaptured, whiteCaptured;
private:
    int size, KO_row, KO_col, passCount, winner;
    bool gameOver;
    Turn turn;
    Cell lastMove{-1, -1};
    std::vector<std::vector<Piece>> grid;
    bool removingDead = false;
    std::vector<std::vector<bool>> deadStones;
    bool inBounds(int x, int y) const;
    bool isOccupied(int r, int c) const;
};
