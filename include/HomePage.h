#pragma once
#include <SFML/Graphics.hpp>
#include "screenState.h"

class HomePageButton {

private:
    sf::FloatRect modeButton{
    {490.f, 300.f}, {300.f, 70.f}
    };

    sf::FloatRect backButton{
        {490.f, 470.f}, {300.f, 60.f}
    };

public:
    ButtonState modeState;

    bool isModeClicked(sf::Vector2f pos) const {
        return modeButton.contains(pos);
    }

    const sf::FloatRect& getModeButton() const {
        return modeButton;
    }
};

void drawHome(
    sf::RenderWindow& window,
    const sf::Font& font,
    const HomePageButton& homeButton
);