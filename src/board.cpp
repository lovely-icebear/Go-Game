#include "board.h"

Board::Board(int s) : size(s), KO_row(-1), KO_col(-1), turn(Turn::Black),
      grid(s, std::vector<Piece>(s, Piece::Empty)), winner(-1), passCount(0), blackCaptured(0), whiteCaptured(0), gameOver(false) {}
const int MAX_DIRECTION = 4;
const int dx[] = {1, -1, 0, 0};
const int dy[] = {0, 0, 1, -1};
const double KOMI = 7.5;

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

std::vector<Cell> Board::getGroup(int r, int c) const {
    std::vector<Cell> group;
    if (!inBounds(r, c)) return group;

    Piece color = grid[r][c];
    std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));

    group.push_back({r, c});
    visited[r][c] = true;

    for (int i = 0; i < (int)group.size(); i++) {      
        int r = group[i].row, c = group[i].col;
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

int Board::countLiberties(const std::vector<Cell>& group) const { // return liberities of a group (component)
    std::vector<std::vector<bool>> counted(size, std::vector<bool>(size, false));
    int liberties = 0;
    for (auto& p : group) {
        for (int d = 0; d < MAX_DIRECTION; d++) {
            int nr = p.row + dx[d], nc = p.col + dy[d];
            if (inBounds(nr, nc) && grid[nr][nc] == Piece::Empty && !counted[nr][nc]) {
                counted[nr][nc] = true;
                liberties++;
            }
        }
    }
    return liberties;
}

void Board::makeMove(int r, int c) {
    passCount = 0;
    Piece me    = (turn == Turn::Black) ? Piece::Black : Piece::White;
    Piece enemy = (me == Piece::White) ? Piece::Black : Piece::White;

    grid[r][c] = me;   
    lastMove = {r, c};

    int last_cap_row = -1, last_cap_col = -1;
    // find groups near by that being captured
    int capturedCount = 0;
    for (int d = 0; d < MAX_DIRECTION; d++) {
        int nr = r + dx[d], nc = c + dy[d];
        if (inBounds(nr, nc) && grid[nr][nc] == enemy) {
            auto group = getGroup(nr, nc);
            if (countLiberties(group) == 0) {
                last_cap_row = group[0].row;
                last_cap_col = group[0].col;
                for (auto& p : group) grid[p.row][p.col] = Piece::Empty;
                capturedCount += group.size();
            }
        }
    }

    KO_row = KO_col = -1;
    if (capturedCount == 1 && countLiberties(getGroup(r, c)) == 1 && getGroup(r, c).size() == 1) 
        KO_row = last_cap_row, KO_col = last_cap_col;
    if (turn == Turn::Black) blackCaptured += capturedCount;
    else whiteCaptured += capturedCount;
    turn = (turn == Turn::Black) ? Turn::White : Turn::Black;
}

MoveResult Board::checkMove(int r, int c) const {
    if (gameOver || removingDead) return MoveResult::Occupied;
    if (!inBounds(r, c)) return MoveResult::OutOfBounds;
    if (isOccupied(r, c)) return MoveResult::Occupied;
    if (r == KO_row && c == KO_col) return MoveResult::KO;
    Board test = *this;
    test.makeMove(r, c);
    if (test.countLiberties(test.getGroup(r, c)) == 0) return MoveResult::Suicide;
    return MoveResult::Success;
}

int Board::getPiece(Piece playerPiece) const {
    int countPiece = 0;
    for(int i = 0; i < size; i++) for(int j = 0; j < size; j++)
        if (at(i, j) == playerPiece) countPiece += 1;
    return countPiece;
}

int Board::getTerritory(Piece playerPiece) const {
    int countTerritory = 0;
    std::vector<std::vector<bool>> visited(size, std::vector<bool>(size, false));
    for(int i = 0; i < size; i++) for(int j = 0; j < size; j++) if (at(i, j) == Piece::Empty && !visited[i][j]) {
        auto group = getGroup(i, j);
        for (auto [u, v] : group) visited[u][v] = true;   
        bool adjacentWhite = false, adjacentBlack = false;
        for(auto [u, v] : group) {
            for(int d = 0; d < MAX_DIRECTION; d++) {
                int r = u + dx[d];
                int c = v + dy[d];
                if (!inBounds(r, c)) continue;
                if (at(r, c) == Piece::White) adjacentWhite = true;
                if (at(r, c) == Piece::Black) adjacentBlack = true;
            }
        }
        if (adjacentWhite && !adjacentBlack && playerPiece == Piece::White) countTerritory += group.size(); 
        if (adjacentBlack && !adjacentWhite && playerPiece == Piece::Black) countTerritory += group.size(); 
    }
    return countTerritory;
}


double Board::getScore(Player player) const {
    Piece playerPiece = (player == Player::A ? Piece::Black : Piece::White);
    return getPiece(playerPiece) + getTerritory(playerPiece) + (playerPiece == Piece::White ? KOMI : 0);
}

Turn Board::getTurn() const {
    return turn; 
}

Cell Board::getLastMove() const {
    return lastMove;
}

void Board::pass() {
    if (gameOver || removingDead) return;
    lastMove = {-1, -1};
    KO_row = KO_col = -1;                
    turn = (turn == Turn::Black) ? Turn::White : Turn::Black;
    passCount++;
    if (passCount >= 2) {
        removingDead = true;
        deadStones.assign(size, std::vector<bool>(size, false));
    }
}

void Board::resign() {
    removingDead = false;
    winner = (turn == Turn::Black ? 1 : 0);
    gameOver = true;
}

int Board::isGameOver() const { // return -1 if not, 0 if A wins, 1 if B wins
    if (!gameOver) return -1;
    if (winner != -1) return winner;      
    return getScore(Player::A) > getScore(Player::B) ? 0 : 1;
}

int Board::getPass() const {
    return passCount;
}

bool Board::isRemovingDead() const {
    return removingDead;
}

bool Board::isDead(int r, int c) const {
    return removingDead && inBounds(r, c) && deadStones[r][c];
}

bool Board::toggleDeadGroup(int r, int c) {
    if (!removingDead || !inBounds(r, c) || grid[r][c] == Piece::Empty)
        return false;
    const bool marked = !deadStones[r][c];
    for (const Cell& cell : getGroup(r, c))
        deadStones[cell.row][cell.col] = marked;
    return true;
}

void Board::confirmDeadRemoval() {
    if (!removingDead) return;
    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (!deadStones[r][c]) continue;
            if (grid[r][c] == Piece::White) ++blackCaptured;
            else if (grid[r][c] == Piece::Black) ++whiteCaptured;
            grid[r][c] = Piece::Empty;
        }
    }
    removingDead = false;
    deadStones.clear();
    gameOver = true;
}

void Board::removeStone(int r, int c) {
    grid[r][c] = Piece::Empty;
}
