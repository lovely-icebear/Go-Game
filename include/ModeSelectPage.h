#pragma once
#include <SFML/Graphics.hpp>
#include "screenState.h"
#include "SaveSlotDialog.h"
#include <string>

const int nBoardSize = 3;
const int boardSize[] = {9,13,19};
const std::string sBoardSize[] = {"9","13","19"};

enum class GameMode {
    TwoPlayer,
    AImode,
    Null,
} ;

extern GameMode gameMode;

class ModeSelectButton {

private:

    sf::FloatRect boardSizeButton{
        {490.f, 250.f}, {300.f, 60.f}
    };

    sf::FloatRect twoPlayersModeButton{
        {490.f, 325.f}, {300.f, 60.f}
    };

    sf::FloatRect AIModeButton{
        {490.f, 400.f}, {300.f, 60.f}
    };

    sf::FloatRect humanColorButton{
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
        {490.f, 475.f}, {300.f, 60.f}
    };

    sf::FloatRect backButton1{
        {24.f, 24.f}, {60.f, 40.f}
    };

    sf::FloatRect backButton2{
        {24.f, 24.f}, {60.f, 40.f}
    };

public:
    ButtonState boardSizeState;
    ButtonState twoPlayersState;
    ButtonState aiState;
    ButtonState loadGameState;
    ButtonState easyAIState;
    ButtonState mediumAIState;
    ButtonState hardAIState;
    ButtonState humanColorState;
    ButtonState backState;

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
        sf::FloatRect  backButton = (gameMode == GameMode::AImode) ? backButton1 : backButton2;
        if (gameMode == GameMode::Null) return backButton.contains(pos);
        else return backButton.contains(pos);
    }

    const sf::FloatRect getBackButton() const {
        sf::FloatRect  backButton = (gameMode == GameMode::AImode) ? backButton1 : backButton2;
        return backButton;
    }

    // AI Mode Button
    bool isAIModeButtonClicked(sf::Vector2f pos) const {
        return AIModeButton.contains(pos);
    }

    const sf::FloatRect& getAIModeButton() const {
        return AIModeButton;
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
    
    // Board Size Button
    bool isBoardSizeButtonClicked(sf::Vector2f pos) const {
        return boardSizeButton.contains(pos);
    }

    const sf::FloatRect& getBoardSizeButton() const {
        return boardSizeButton;
    }

    const sf::FloatRect& getHumanColorButton() const {
        return humanColorButton;
    }

    Turn humanColor = Turn::Black;
    int boardSizeID = 0;

};

void drawModeSelect(
    sf::RenderWindow& window,
    const sf::Font& font,
    const ModeSelectButton& gameModeButton
); 

void setTwoPlayersMode(Game & game);

void setEasyAIMode(Game & game, Turn humanColor = Turn::Black);

void setMediumAIMode(Game & game, Turn humanColor = Turn::Black);

void setHardAIMode(Game & game, Turn humanColor = Turn::Black);

// Handles a left-button release on the mode-select screen (moved out of main.cpp).
void handleModeSelectRelease(
    ModeSelectButton& modeSelectButton,
    Game& game,
    Screen& screen,
    SaveSlotDialog& saveSlotDialog
);
