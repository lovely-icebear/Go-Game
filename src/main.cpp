#include <bits/stdc++.h>
using namespace std;

#include "board.h"
#include "boardUI.h"


int main() {
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Go Game"
    );

    window.setFramerateLimit(60);

    Board board(9);
    BoardUI ui(board);

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    bool success = ui.handleClick(
                        window,
                        mouse->position
                    );
                }
            }
        }

        window.clear(sf::Color(100, 150, 100));
        ui.draw(window);
        window.display();
    }

    return 0;
}