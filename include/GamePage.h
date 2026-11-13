#pragma once
#include <SFML/Graphics.hpp>
#include "boardUI.h"
#include "screenState.h"
#include <string.h>

class GamePageButton {

private:
    sf::FloatRect passButton{
        {680.f, 225.f}, {220.f, 60.f}
    };

    sf::FloatRect backButton{
        {680.f, 525.f}, {220.f, 60.f}
    };
    
    sf::FloatRect undoButton{
        {680.f, 300.f}, {220.f, 60.f}
    };

    sf::FloatRect redoButton{
        {680.f, 375.f}, {220.f, 60.f}
    };

    sf::FloatRect resetButton{
        {680.f, 450.f}, {220.f, 60.f}
    };

    sf::Vector2f currentPlayerNamePos {
        790.f, 165.f
    };

    sf::Vector2f lastMoveStateNamePos {
        790.f, 200.f
    };

public:
    // Pass
    bool isPassButtonClick(sf::Vector2f pos) const {
        return passButton.contains(pos);
    }

    const sf::FloatRect& getPassButton() const {
        return passButton;
    }

    // BackButton
    bool isBackButtonClick(sf::Vector2f pos) const {
        return backButton.contains(pos);
    }

    const sf::FloatRect& getBackButton() const {
        return backButton;
    }
    
    // Undo
    bool isUndoButtonClick(sf::Vector2f pos) const {
        return undoButton.contains(pos);
    }

    const sf::FloatRect& getUndoButton() const {
        return undoButton;
    }

    // Redo

    bool isRedoButtonClick(sf::Vector2f pos) const {
        return redoButton.contains(pos);
    }

    const sf::FloatRect& getRedoButton() const {
        return redoButton;
    }

    // Reset 

    bool isResetButtonClick(sf::Vector2f pos) const {
        return resetButton.contains(pos);
    }

    const sf::FloatRect& getResetButton() const {
        return resetButton;
    }

    //Current Player
    std::string getCurrentPlayerName(const BoardUI& ui) {
        const std::string s = "Turn: ";
        if (ui.game.getBoard().getTurn() == Turn::Black) {
            return s + "Black";
        }
        else return s + "White";
    }

    sf::Vector2f getCurrentPlayerNamePosition() {
        return currentPlayerNamePos;
    }

    //Last Move State
    std::string getLastMoveStateName(const BoardUI& ui) {
        switch (ui.game.lastMoveState) {
            case MoveResult::Occupied:
                return "Occupied";
            case MoveResult::KO:
                return "KO";
            case MoveResult::OutOfBounds:
                return "Out of Bound";
            case MoveResult::Success:
                return "Success";
            case MoveResult::Suicide:
                return "Suicide";
        }
        return "";
    }

    sf::Vector2f getLastMoveStateNamePosition() {
        return lastMoveStateNamePos;
    }
};

void drawPlaying(
    sf::RenderWindow& window,
    const BoardUI& ui,
    const sf::Font& font,
    GamePageButton& gamePageButton
);
