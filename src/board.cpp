#include "board.h"

Board::Board(int s) : size(s), turn(Turn::peopleA), grid(s, std::vector<Piece>(s, Piece::Empty)) {}
const int MAX_DIRECTION = 4;
const int dx[] = {1, -1, 0, 0};
const int dy[] = {0, 0, 1, -1};

int Board::getSize() const {
    return size;
}

Piece Board::at(int r, int c) const {
    return grid[r][c];
}

bool Board::inBounds(int r, int c) const {
    return (0 <= r && r < Board::getSize()) && (0 <= c && c < Board::getSize());
}

bool Board::isOccupied(int r, int c) const { 
    if (grid[r][c] != Piece::Empty) return true;
    return false;
}

std::vector<std::pair<int,int>> Board::getGroup(int r, int c) const { // find a group (component)
    std::vector<std::pair<int,int>> group;
    if (!inBounds(r, c) || grid[r][c] == Piece::Empty) return group;

    Piece color = grid[r][c];
    std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));

    group.push_back({r, c});
    visited[r][c] = true;

    for (int i = 0; i < group.size(); i++) {      
        int r = group[i].first, c = group[i].second;
        for (int d = 0; d < MAX_DIRECTION; d++) {
            int nr = r + dx[d], nc = c + dy[d];
            if (inBounds(nr, nc) && !visited[nr][nc] && grid[nr][nc] == color) {
                visited[nr][nc] = true;
                group.push_back({nr, nc});
            }
        }
    }
    return group;
}

int Board::countLiberties(const std::vector<std::pair<int,int>>& group) const { // return liberities of a group (component)
    std::vector<std::vector<bool>> counted(size, std::vector<bool>(size, false));
    int liberties = 0;
    for (auto& p : group) {
        for (int d = 0; d < MAX_DIRECTION; d++) {
            int nr = p.first + dx[d], nc = p.second + dy[d];
            if (inBounds(nr, nc) && grid[nr][nc] == Piece::Empty && !counted[nr][nc]) {
                counted[nr][nc] = true;
                liberties++;
            }
        }
    }
    return liberties;
}

<<<<<<< Updated upstream
bool Board::makeMove(int r, int c) {
    if (!isValidMove(r, c)) return false;
=======
MoveResult Board::makeMove(int r, int c) {
    if (!inBounds(r, c)) return MoveResult::OutOfBounds;
    if (isOccupied(r, c)) return MoveResult::Occupied;
    if (r == KO_row && c == KO_col) return MoveResult::KO;
>>>>>>> Stashed changes

    Piece me    = (turn == Turn::peopleA) ? Piece::White : Piece::Black;
    Piece enemy = (me == Piece::White) ? Piece::Black : Piece::White;

    auto backup = grid; // for roll-back    
    grid[r][c] = me;

    // find groups near by that being captured
    int capturedCount = 0;
    for (int d = 0; d < 4; d++) {
        int nr = r + dx[d], nc = c + dy[d];
        if (inBounds(nr, nc) && grid[nr][nc] == enemy) {
            auto group = getGroup(nr, nc);
            if (countLiberties(group) == 0) {
                for (auto& p : group) grid[p.first][p.second] = Piece::Empty;
                capturedCount += group.size();
            }
        }
    }

    // ignore self-kill
    if (capturedCount == 0 && countLiberties(getGroup(r, c)) == 0) {
        grid = backup;
        return MoveResult::Suicide;
    }

    turn = (turn == Turn::peopleA) ? Turn::peopleB : Turn::peopleA;
<<<<<<< Updated upstream
    return true;
=======
    return MoveResult::Success;
}

int Board::getScore(Player player) const {
    return (player == Player::A ? scoreA : scoreB);
}

Turn Board::getTurn() const {
    return turn; 
>>>>>>> Stashed changes
}