#pragma once
#include <vector>

enum class Piece { Empty = 0, Black = 1, White = 2 };
enum class Turn { peopleA = 1, peopleB = 2 };
enum MoveResult {
    Occupied = 0,
    Suicide = 1,
    KO = 2,
    OutOfBounds = 3,
    Success = 4
};
struct Point { int r, c; };

class Board {
public:
    explicit Board(int size = 9);

    int  getSize() const;
    Piece at(int r, int c) const;
<<<<<<< Updated upstream
    void colorBoard(int r, int c, int color); 
    bool makeMove(int r, int c);
=======
    MoveResult makeMove(int r, int c);
    int getScore(Player player) const;
    Turn getTurn() const;
>>>>>>> Stashed changes
private:
    int size;
    Turn turn;
    std::vector<std::vector<Piece>> grid;
    std::vector<std::pair<int,int>> getGroup(int r, int c) const;
    int countLiberties(const std::vector<std::pair<int,int>> &group) const;
    bool inBounds(int x, int y) const;
<<<<<<< Updated upstream
    bool isValidMove(int r, int c) const;
};
=======
    bool isOccupied(int r, int c) const;
};
>>>>>>> Stashed changes
