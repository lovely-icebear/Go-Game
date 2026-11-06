#pragma once
#include <SFML/Graphics.hpp>
#include "boardUI.h"

class GamePageButton {

private:
    sf::FloatRect backButton{
        {680.f, 500.f}, {220.f, 60.f}
    };

public:
    bool isBackButtonClick(sf::Vector2f pos) const {
        return backButton.contains(pos);
    }

    const sf::FloatRect& getBackButton() const {
        return backButton;
    }
};

void drawPlaying(
    sf::RenderWindow& window,
    const BoardUI& ui,
    const sf::Font& font,
    GamePageButton& gamePageButton
);