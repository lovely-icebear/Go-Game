#pragma once

#include "board.h"
#include "boardUI.h"


enum class Screen {
    Home,
    ModeSelect,
    Playing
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

void drawBackButton(sf::RenderWindow& window, sf::FloatRect bounds);
void drawUndoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled);
void drawRedoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled);
