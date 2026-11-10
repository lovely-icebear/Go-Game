/* Test Undo/Redo cua Game - khong can SFML
 Bien dich:
 g++ -std=c++17 -g -Iinclude src/board.cpp src/game.cpp test_game.cpp -o test_game
Chay:      ./test_game
*/
#include "game.h"
#include <iostream>

static int failed = 0;
#define CHECK(cond) do { if (!(cond)) { std::cout << "FAIL (dong " << __LINE__ << "): " #cond "\n"; failed++; } } while (0)

int main() {
    // 1. Chua co gi thi undo/redo that bai
    { Game g(9);
      CHECK(!g.undo());
      CHECK(!g.redo()); }

    // 2. Di 2 nuoc roi undo tung nuoc
    { Game g(9);
      CHECK(g.play(0, 0) == MoveResult::Success);   // Trang
      CHECK(g.play(1, 1) == MoveResult::Success);   // Den
      CHECK(g.undo());
      CHECK(g.getBoard().at(1, 1) == Piece::Empty);
      CHECK(g.getBoard().at(0, 0) == Piece::Black);
      CHECK(g.undo());
      CHECK(g.getBoard().at(0, 0) == Piece::Empty);
      CHECK(!g.undo()); }                           // het lich su

    // 3. Redo lam lai dung thu tu
    { Game g(9);
      g.play(0, 0); g.play(1, 1);
      g.undo(); g.undo();
      CHECK(g.redo());
      CHECK(g.getBoard().at(0, 0) == Piece::Black);
      CHECK(g.redo());
      CHECK(g.getBoard().at(1, 1) == Piece::White);
      CHECK(!g.redo()); }

    // 4. Nuoc di khong hop le: khong luu lich su
    { Game g(9);
      g.play(0, 0);
      CHECK(g.play(0, 0) != MoveResult::Success);   // o da co quan
      CHECK(g.undo());                              // chi lui duoc 1 nuoc (nuoc hop le)
      CHECK(!g.undo()); }

    // 5. Di nuoc moi sau undo thi xoa redo
    { Game g(9);
      g.play(0, 0); g.play(1, 1);
      g.undo();
      CHECK(g.play(5, 5) == MoveResult::Success);
      CHECK(!g.redo()); }

    // 6. Undo khoi phuc quan bi bat va diem
    { Game g(9);
      g.play(0, 1);   // Trang
      g.play(0, 0);   // Den (se bi bat)
      g.play(1, 0);   // Trang bat quan Den o (0,0)
      CHECK(g.getBoard().at(0, 0) == Piece::Empty);
      g.undo();
      CHECK(g.getBoard().at(0, 0) == Piece::White); // quan bi bat quay lai
      CHECK(g.getBoard().at(1, 0) == Piece::Empty); }

    // 7. Undo tra lai dung luot
    { Game g(9);
      g.play(0, 0);
      g.undo();
      g.play(2, 2);
      CHECK(g.getBoard().at(2, 2) == Piece::Black); } // van la Trang di truoc

    // 8. reset xoa sach ban va lich su
    { Game g(9);
      g.play(0, 0);
      g.reset();
      CHECK(g.getBoard().at(0, 0) == Piece::Empty);
      CHECK(!g.undo()); }

    if (failed == 0) std::cout << "Tat ca test deu PASS\n";
    else std::cout << failed << " test FAIL\n";
    return failed;
}