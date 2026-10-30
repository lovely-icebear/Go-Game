#pragma once

enum class GameMode {
    TwoPlayer,
};

class GameModeButton {

private:
    sf::FloatRect twoPlayersModeButton{
    {490.f, 300.f}, {300.f, 70.f}
    };

    sf::FloatRect backButton{
        {490.f, 470.f}, {300.f, 60.f}
    };

public:
    bool isTwoPlayersModeButtonClicked(sf::Vector2f pos) const {
        return twoPlayersModeButton.contains(pos);
    }

    const sf::FloatRect& getTwoPlayersModeButton() const {
        return twoPlayersModeButton;
    }
};