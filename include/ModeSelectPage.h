#pragma once
#include <SFML/Graphics.hpp>
#include "screenState.h"

enum class GameMode {
    TwoPlayer,
};

class ModeSelectButton {

private:
    sf::FloatRect twoPlayersModeButton{
        {490.f, 250.f}, {300.f, 60.f}
    };

    sf::FloatRect easyAIModeButton{
        {490.f, 325.f}, {300.f, 60.f}
    };

    sf::FloatRect mediumAIModeButton{
        {490.f, 400.f}, {300.f, 60.f}
    };

    sf::FloatRect hardAIModeButton{
        {490.f, 475.f}, {300.f, 60.f}
    };

    sf::FloatRect loadGameButton{
        {490.f, 550.f}, {300.f, 60.f}
    };

    sf::FloatRect backButton{
        {490.f, 625.f}, {300.f, 60.f}
    };

public:
    // TwoPlayer Mode Button
    bool isTwoPlayersModeButtonClicked(sf::Vector2f pos) const {
        return twoPlayersModeButton.contains(pos);
    }

    const sf::FloatRect& getTwoPlayersModeButton() const {
        return twoPlayersModeButton;
    }

    // Load Game
    bool isLoadGameButtonClicked(sf::Vector2f pos) const {
        return loadGameButton.contains(pos);
    }

    const sf::FloatRect& getLoadGameButton() const {
        return loadGameButton;
    }

    // Back button
    bool isBackButtonClicked(sf::Vector2f pos) const {
        return backButton.contains(pos);
    }

    const sf::FloatRect& getBackButton() const {
        return backButton;
    }

    // EasyAI Button
    bool isEasyAIModeButtonClicked(sf::Vector2f pos) const {
        return easyAIModeButton.contains(pos);
    }

    const sf::FloatRect& getEasyAIModeButton() const {
        return easyAIModeButton;
    }

    // MediumAI Button
    bool isMediumAIModeButtonClicked(sf::Vector2f pos) const {
        return mediumAIModeButton.contains(pos);
    }

    const sf::FloatRect& getMediumAIModeButton() const {
        return mediumAIModeButton;
    }

    // HardAI Button
    bool isHardAIModeButtonClicked(sf::Vector2f pos) const {
        return hardAIModeButton.contains(pos);
    }

    const sf::FloatRect& getHardAIModeButton() const {
        return hardAIModeButton;
    }

};

void drawModeSelect(
    sf::RenderWindow& window,
    const sf::Font& font,
    const ModeSelectButton& gameModeButton
); 

void setTwoPlayersMode(Game & game);

void setEasyAIMode(Game & game);

void setMediumAIMode(Game & game);

void setHardAIMode(Game & game);
