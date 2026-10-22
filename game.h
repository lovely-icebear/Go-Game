class Game {
public:
    Game(int size = 19);

    MoveResult playMove(int r, int c);
    void pass();
    void undo();
    void redo();
    void reset();

    Cell currentPlayer() const;
    const Board& board() const;
    Point lastMove() const;
    int  capturedByBlack() const;
    int  capturedByWhite() const;
    bool isGameOver() const;
    std::vector<Point> lastCaptured() const;
};
