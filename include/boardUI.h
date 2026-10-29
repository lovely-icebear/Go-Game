
#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include "board.h"

class BoardUI {

public:
    Board& board;
    BoardUI(Board& b);

    void draw(sf::RenderWindow& window) const;
    bool handleClick(const sf::RenderWindow& window, sf::Vector2i pixel);

private:
    // Fixed board dimensions
    static constexpr float BOARD_SIZE = 560.f;
    static constexpr float PADDING = 35.f;
    static constexpr float LINE_WIDTH = 2.f;

    static constexpr float X = 100.f;
    static constexpr float Y = 60.f;
};
