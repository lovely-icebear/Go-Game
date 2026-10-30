#include <iostream>
#include "board.h"
using namespace std;

void printBoard(const Board& b) {
    int n = b.getSize();

    cout << "   ";
    for (int c = 0; c < n; c++) cout << c % 10 << ' ';
    cout << '\n';

    for (int r = 0; r < n; r++) {
        cout << (r < 10 ? " " : "") << r << ' ';
        for (int c = 0; c < n; c++) {
            Piece p = b.at(r, c);
            char ch = '.';
            if (p == Piece::White) ch = 'O';
            else if (p == Piece::Black) ch = 'X';
            cout << ch << ' ';
        }
        cout << '\n';
    }
}

int main() {
    Board board(9);
    while (true) {
        printBoard(board);        
        cout << board.getScore(1) << ' ' << board.getScore(2) << endl;
        cout << "Nhap hang va cot (-1 de thoat): ";
        int r, c;
        if (!(cin >> r) || r == -1) break;
        if (!(cin >> c)) break;

        board.makeMove(r, c);
    }
    return 0;
}