#pragma once
#include <SFML/Graphics.hpp>
#include "boardUI.h"
#include "screenState.h"
#include <string.h>

class GamePageButton {

private:
    sf::FloatRect backButton{
        {680.f, 500.f}, {220.f, 60.f}
    };
    
    sf::FloatRect undoButton{
        {680.f, 300.f}, {220.f, 60.f}
    };

    sf::FloatRect redoButton{
        {680.f, 400.f}, {220.f, 60.f}
    };

    sf::Vector2f currentPlayerNamePos {
        790.f, 250.f
    };

public:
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
};

void drawPlaying(
    sf::RenderWindow& window,
    const BoardUI& ui,
    const sf::Font& font,
    GamePageButton& gamePageButton
);