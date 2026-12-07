#pragma once
#include <SFML/Graphics.hpp>
#include "boardUI.h"
#include "screenState.h"
#include "SaveSlotDialog.h"
#include "ConfirmDialog.h"
#include <string>

class GamePageButton {

private:
    sf::FloatRect passButton{
        {165.f, 627.5f}, {65.f, 65.f}
    };

    sf::FloatRect finishButton{
        {752.f, 540.f}, {240.f, 80.f}
    };

    sf::FloatRect undoButton{
        {238.f, 627.5f}, {65.f, 65.f}
    };

    sf::FloatRect redoButton{
        {311.f, 627.5f}, {65.f, 65.f}
    };

    sf::FloatRect resignButton{
        {384.f, 627.5f}, {65.f, 65.f}
    };

    sf::FloatRect resetButton{
        {457.f, 627.5f}, {65.f, 65.f}
    };

    sf::FloatRect saveGameButton{
        {530.f, 627.5f}, {65.f, 65.f}
    };

    sf::FloatRect backButton{
        {24.f, 24.f}, {60.f, 40.f}
    };

    sf::Vector2f currentPlayerNamePos {
        790.f, 90.f
    };

    sf::Vector2f captureNotificationPos {
        872.f, 450.f
    };

    sf::Vector2f lastMoveStateNamePos {
        872.f, 400.f
    };

public:
    ButtonState backState;
    ButtonState saveGameState;
    ButtonState passState;
    ButtonState finishState;
    ButtonState undoState;
    ButtonState redoState;
    ButtonState resignState;
    ButtonState resetState;
    ButtonState playAgainState;
    ButtonState resultModeState;
    ButtonState resultHomeState;

    sf::FloatRect getPlayAgainButton(sf::Vector2f center) const {
        return {{center.x - 280.f, center.y + 65.f}, {170.f, 55.f}};
    }

    sf::FloatRect getResultModeButton(sf::Vector2f center) const {
        return {{center.x - 85.f, center.y + 65.f}, {170.f, 55.f}};
    }

    sf::FloatRect getResultHomeButton(sf::Vector2f center) const {
        return {{center.x + 110.f, center.y + 65.f}, {170.f, 55.f}};
    }

    // Pass
    bool isPassButtonClick(sf::Vector2f pos) const {
        return passButton.contains(pos);
    }

    const sf::FloatRect& getPassButton() const {
        return passButton;
    }

    const sf::FloatRect& getFinishButton() const {
        return finishButton;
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

    // Resign
    bool isResignButtonClick(sf::Vector2f pos) const {
        return resignButton.contains(pos);
    }

    const sf::FloatRect& getResignButton() const {
        return resignButton;
    }

    // Reset 

    bool isResetButtonClick(sf::Vector2f pos) const {
        return resetButton.contains(pos);
    }

    const sf::FloatRect& getResetButton() const {
        return resetButton;
    }

    // Save Game
    bool isSaveGameButtonClick(sf::Vector2f pos) const {
        return saveGameButton.contains(pos);
    }

    const sf::FloatRect& getSaveGameButton() const {
        return saveGameButton;
    }

    //Last Move State
    std::string getLastMoveStateName(const BoardUI& ui) {
        switch (ui.game.lastMoveState) {
            case MoveResult::Occupied:
                return tr(TextId::Occupied);
            case MoveResult::KO:
                return tr(TextId::Ko);
            case MoveResult::OutOfBounds:
                return tr(TextId::OutOfBounds);
            case MoveResult::Success:
                return tr(TextId::Success);
            case MoveResult::Suicide:
                return tr(TextId::Suicide);
        }
        return "";
    }

    sf::Vector2f getLastMoveStateNamePosition() {
        return lastMoveStateNamePos;
    }

    //Capture Notification
    sf::Vector2f getCaptureNotificationPosition() {
        return captureNotificationPos;
    }
};

void drawPlaying(
    sf::RenderWindow& window,
    const BoardUI& ui,
    const sf::Font& font,
    GamePageButton& gamePageButton
);

void drawGameResultPanel(
    sf::RenderWindow& window,
    const sf::Font& font,
    const Board& board,
    const GamePageButton& gamePageButton
);

// Handles a left-button release on the game screen (moved out of main.cpp).
void handleGamePageRelease(
    GamePageButton& gamePageButton,
    Game& game,
    Screen& screen,
    SaveSlotDialog& saveSlotDialog,
    ConfirmDialog& confirmDialog,
    ConfirmKind& pendingConfirmation
);
