#include "AI.h"
#include <vector>
#include <algorithm>

AI::AI() : rng(std::random_device{}()) {}

bool AI::isOwnEye(const Board& board, int r, int c) const {
    Piece me = (board.getTurn() == Turn::Black) ? Piece::Black : Piece::White;
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};

    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= board.getSize() || nc < 0 || nc >= board.getSize()) continue;  
        if (board.at(nr, nc) != me) return false;
    }
    return true;
}

Cell AI::chooseEasyMove(const Board& board) { // return {-1, -1} means pass
    if (board.getPass() == 1) return {-1, -1};

    int size = board.getSize();

    int stones = 0;
    for (int r = 0; r < size; r++)
        for (int c = 0; c < size; c++)
            if (board.at(r, c) != Piece::Empty) stones++;
    if (stones * 4 > size * size * 3) return {-1, -1};

    std::vector<Cell> moves;
    for (int r = 0; r < size; r++)
        for (int c = 0; c < size; c++)
            if (board.checkMove(r, c) == MoveResult::Success && !isOwnEye(board, r, c))
                moves.push_back({r, c});

    if (moves.empty()) return {-1, -1};

    std::uniform_int_distribution<int> pick(0, (int)moves.size() - 1);
    return moves[pick(rng)];
}

Cell AI::chooseMediumMove(const Board& board) { // return {-1, -1} means pass
    return chooseEasyMove(board);
}

Cell AI::chooseHardMove(const Board& board) { // return {-1, -1} means pass
    return chooseEasyMove(board);
}

static Piece colorToMove(const Board& board) {
    return board.getTurn() == Turn::Black ? Piece::Black : Piece::White;
}

double AI::evaluate(const Board& board) const { // in bot's view
    Player mine  = (me == Piece::Black) ? Player::A : Player::B;
    Player enemy = (me == Piece::Black) ? Player::B : Player::A;
    return board.getScore(mine) - board.getScore(enemy);
}


// see AI 01
std::vector<Cell> AI::getCandidates(const Board& board, int limit) const {
    int n = board.getSize();
    bool moverIsMe = (colorToMove(board) == me);

    bool empty = true;
    for (int r = 0; r < n && empty; r++)
        for (int c = 0; c < n && empty; c++)
            if (board.at(r, c) != Piece::Empty) empty = false;
    if (empty) return { {n / 2, n / 2} };

    std::vector<std::pair<double, Cell>> scored;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            bool near = false;
            for (int dr = -2; dr <= 2 && !near; dr++)
                for (int dc = -2; dc <= 2 && !near; dc++) {
                    int nr = r + dr, nc = c + dc;
                    if (nr >= 0 && nr < n && nc >= 0 && nc < n && board.at(nr, nc) != Piece::Empty)
                        near = true;
                }
            if (!near) continue;
            if (board.checkMove(r, c) != MoveResult::Success) continue;   
            if (isOwnEye(board, r, c)) continue;                          

            Board next = board;
            next.makeMove(r, c);
            double s = evaluate(next);
            if (!moverIsMe) s = -s; // change to bot's view
            scored.push_back({s, {r, c}});
        }
    }

    std::sort(scored.begin(), scored.end(),
              [](const std::pair<double, Cell>& a, const std::pair<double, Cell>& b) {
                  return a.first > b.first;
              });
    std::vector<Cell> result;
    for (int i = 0; i < (int)scored.size() && i < limit; i++) result.push_back(scored[i].second);
    return result;
}

// Minimax: bot's turn -> choose max score; enemy's turn: choose min score
double AI::minimax(const Board& board, int depth) {
    if (depth == 0) return evaluate(board);             // no depth -> evaluate

    std::vector<Cell> moves = getCandidates(board, 8);
    if (moves.empty()) return evaluate(board);           // no move -> evaluate

    bool maximizing = (colorToMove(board) == me);
    double best = maximizing ? -1e9 : 1e9;
    for (const Cell& m : moves) {
        Board next = board;                              
        next.makeMove(m.row, m.col);
        double v = minimax(next, depth - 1);
        if (maximizing) best = std::max(best, v);
        else            best = std::min(best, v);
    }
    return best;
}

// 4. Bot Medium: Minimax depth 2
Cell AI::chooseMediumMove(const Board& board) {
    me = colorToMove(board);                            

    // Enemy passes and bot's score is greater => End game
    if (board.getPass() == 1 && evaluate(board) > 0) return {-1, -1};

    std::vector<Cell> moves = getCandidates(board, 8);
    if (moves.empty()) return {-1, -1};                  

    // Test move: put piece and evaluate
    std::vector<std::pair<double, Cell>> scored;
    for (const Cell& m : moves) {
        Board next = board;
        next.makeMove(m.row, m.col);
        scored.push_back({minimax(next, 1), m});
    }
    std::sort(scored.begin(), scored.end(),
              [](const std::pair<double, Cell>& a, const std::pair<double, Cell>& b) {
                  return a.first > b.first;
              });

    int chosen = 0;
    std::uniform_int_distribution<int> percent(0, 99);
    if (percent(rng) < 25) {
        int top = std::min(3, (int)scored.size());
        std::uniform_int_distribution<int> pick(0, top - 1);
        chosen = pick(rng);
    }
    return scored[chosen].second;
}

// Minimax + Alpha-Beta
//   alpha: diem toi thieu ma bot chac chan dat duoc
//   beta : diem toi da ma doi thu cho phep bot dat
//   alpha >= beta -> cac nuoc con lai khong lam thay doi ket qua -> bo qua (cat tia)
double AI::alphaBeta(const Board& board, int depth, double alpha, double beta) {
    if (depth == 0) return evaluate(board);

    std::vector<Cell> moves = getCandidates(board, 8);
    if (moves.empty()) return evaluate(board);

    bool maximizing = (colorToMove(board) == me);
    for (const Cell& m : moves) {
        Board next = board;
        next.makeMove(m.row, m.col);
        double v = alphaBeta(next, depth - 1, alpha, beta);
        if (maximizing) alpha = std::max(alpha, v);
        else            beta  = std::min(beta, v);
        if (alpha >= beta) break;                        // cat tia
    }
    return maximizing ? alpha : beta;
}

// Bot Hard: Minimax + Alpha-Beta, khong co y chon sai.
// Ban 9x9: nhin truoc 4 nuoc. Ban lon hon co nhieu nuoc hon nen chi nhin 3 nuoc de khong qua cham.
Cell AI::chooseHardMove(const Board& board) {
    me = colorToMove(board);
    int depth = (board.getSize() <= 9) ? 4 : 3;
    if (board.getPass() == 1 && evaluate(board) > 0) return {-1, -1};

    std::vector<Cell> moves = getCandidates(board, 8);
    if (moves.empty()) return {-1, -1};

    Cell best = moves[0];
    double alpha = -1e9;
    for (const Cell& m : moves) {
        Board next = board;
        next.makeMove(m.row, m.col);
        double v = alphaBeta(next, depth - 1, alpha, 1e9);
        if (v > alpha) { alpha = v; best = m; }          // giu nuoc tot nhat
    }
    return best;
}