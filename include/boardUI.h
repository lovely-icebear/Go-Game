
#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <string>
#include <stdexcept>
#include "game.h"

class BoardUI {

public:
    Game& game;
    sf::Font font;
    explicit BoardUI(Game& g);
    
    void draw(sf::RenderWindow& window) const;
    void drawHoverStone(sf::RenderWindow& window) const;
    MoveResult handleClick(const sf::RenderWindow& window, sf::Vector2i pixel);
    // void drawScore(sf::RenderWindow& window) const; 

private:
    sf::Texture boardTexture;
    sf::Texture blackStoneTexture;
    sf::Texture whiteStoneTexture;

    // Fixed board dimensions
    static constexpr float BOARD_SIZE = 560.f;
    static constexpr float PADDING = 35.f;
    static constexpr float LINE_WIDTH = 2.f;

    static constexpr float X = 100.f;
    static constexpr float Y = 60.f;
};
