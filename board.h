#include <bits/stdc++.h>
using namespace std;

struct Board {
    int sizeBoard;
    vector<vector<int>> board;
    Board(int _sizeBoard = 9) {
        sizeBoard = _sizeBoard;
        board.resize(_sizeBoard, vector<int>(_sizeBoard, 0));
    }
};
