#include <bits/stdc++.h>
using namespace std;

struct Board {
    int sizeBoard;
    vector<vector<int>> state;
    Board(int _sizeBoard = 9) {
        sizeBoard = _sizeBoard;
        state.resize(_sizeBoard, vector<int>(_sizeBoard, 0));
    }
};
