#pragma once

#include "board.h"
#include "boardUI.h"


enum class Screen {
    Home,
    ModeSelect,
    Playing
};

struct GameSession {
    Board board;
    BoardUI boardUI;

    GameSession(int n);
};

void drawText(
    sf::RenderWindow& window,
    const sf::Font& font,
    const std::string& str,
    unsigned int size,
    sf::Vector2f position
) ;

void drawButton(
    sf::RenderWindow& window,
    const sf::Font& font,
    sf::FloatRect bounds,
    const std::string& label,
    bool selected = false
) ;