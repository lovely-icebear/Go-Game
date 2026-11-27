#include <iostream>
using namespace std;

#include "constants.h"
#include "board.h"
#include "boardUI.h"
#include "screenState.h"
#include "ModeSelectPage.h"
#include "HomePage.h" 
#include "GamePage.h"
#include "game.h"
#include "SaveSlotDialog.h"
#include "ConfirmDialog.h"

GameMode gameMode = GameMode::Null;

int main() {
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Go Game"
    );

    window.setFramerateLimit(FrameRate);

    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("assets/backgrounds/moss-mountains.png")) {
        std::cerr << "Cannot load background texture\n";
        return 1;
    }

    backgroundTexture.setSmooth(true);

    sf::Sprite backgroundSprite(backgroundTexture);

    const auto textureSize = backgroundTexture.getSize();
    const auto windowSize = window.getSize();  

    backgroundSprite.setScale(
        sf::Vector2f{
            static_cast<float>(windowSize.x) / textureSize.x,
            static_cast<float>(windowSize.y) / textureSize.y
        }
    );

    sf::Font font;
    if (!font.openFromFile("assets/fonts/DejaVuSans.ttf")) {
        std::cerr << "Cannot load font\n";
        return 1;
    }

    Screen screen = Screen::Home;

    Game game(9);
    BoardUI ui(game);

    HomePageButton homeButton;
    ModeSelectButton modeSelectButton;
    GamePageButton gamePageButton;
    SaveSlotDialog saveSlotDialog;
    ConfirmDialog confirmDialog;
    ConfirmKind pendingConfirmation = ConfirmKind::Closed;

    while (window.isOpen()) {
        bool blockInputThisFrame = false;
        if (screen == Screen::Playing) {
            game.captureNotification.updateRemainTime();
            game.captureNotification.updateNotice(game.getBoard());
        }
        if (screen == Screen::Playing && !saveSlotDialog.isOpen() &&
            !confirmDialog.isOpen() && game.getBoard().isGameOver() < 0) {
            const PlayerConfig& player = game.getBoard().getTurn() == Turn::Black
                ? game.blackPlayer : game.whitePlayer;
            if (player.type == PlayerType::AI) {
                blockInputThisFrame = true;
                game.aiMove();
            }
        }
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }
            if (confirmDialog.isOpen()) {
                blockInputThisFrame = true;
                if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape) {
                        confirmDialog.close();
                        pendingConfirmation = ConfirmKind::Closed;
                    }
                }
                if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        const auto result = confirmDialog.handleClick(
                            window.mapPixelToCoords(mouse->position),
                            window.getView().getCenter());
                        if (result == ConfirmResult::Confirmed) {
                            if (pendingConfirmation == ConfirmKind::Reset) {
                                game.reset();
                            } else if (pendingConfirmation == ConfirmKind::Resign) {
                                game.resign();
                            }
                        }
                        if (result != ConfirmResult::None) {
                            pendingConfirmation = ConfirmKind::Closed;
                        }
                    }
                }
                continue;
            }
            if (screen == Screen::Playing &&
                !saveSlotDialog.isOpen() &&
                game.getBoard().isGameOver() < 0) {
                const PlayerConfig& currentPlayer =
                    game.getBoard().getTurn() == Turn::Black
                        ? game.blackPlayer : game.whitePlayer;

                if (currentPlayer.type == PlayerType::AI) {
                    blockInputThisFrame = true;
                }
            }

            if (blockInputThisFrame) continue;

            if (saveSlotDialog.isOpen()) {
                if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        const auto pos = window.mapPixelToCoords(mouse->position);
                        if (saveSlotDialog.handleClick(pos, game)) {
                            screen = Screen::Playing;
                        }
                    }
                }
                continue;
            }
            if (screen == Screen::Home) {
                if (const auto* mouse =
                        event->getIf<sf::Event::MouseButtonPressed>()) {

                    if (mouse->button == sf::Mouse::Button::Left) {
                        sf::Vector2f pos = window.mapPixelToCoords(mouse->position);

                        if (homeButton.isModeClicked(pos)) {
                            screen = Screen::ModeSelect;
                            gameMode = GameMode::Null;
                        }
                    }
                }
            }
            else if (screen == Screen::ModeSelect) {
                if (const auto* mouse =
                        event->getIf<sf::Event::MouseButtonPressed>()) {

                    if (mouse->button == sf::Mouse::Button::Left) {
                        sf::Vector2f pos =
                            window.mapPixelToCoords(mouse->position);
                            
                        if (gameMode == GameMode::Null) {
                            if (modeSelectButton.isTwoPlayersModeButtonClicked(pos)) {
                                gameMode = GameMode::TwoPlayer;
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setTwoPlayersMode(game);
                                screen = Screen::Playing;
                            }
                            else if (modeSelectButton.isAIModeButtonClicked(pos)) {
                                gameMode = GameMode::AImode;
                            }
                            else if (modeSelectButton.isLoadGameButtonClicked(pos)) {
                            saveSlotDialog.open(SaveSlotMode::Load);
                            }
                        }
                        else if (gameMode == GameMode::AImode) {
                            if (modeSelectButton.isEasyAIModeButtonClicked(pos)) {
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setEasyAIMode(game);
                                screen = Screen::Playing;
                            }
                            
                            else if (modeSelectButton.isMediumAIModeButtonClicked(pos)) {
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setMediumAIMode(game);
                                screen = Screen::Playing;
                            }

                            else if (modeSelectButton.isHardAIModeButtonClicked(pos)) {
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setHardAIMode(game);
                                screen = Screen::Playing;
                            }
                        }
                        if (modeSelectButton.isBackButtonClicked(pos)) {
                            if (gameMode == GameMode::AImode) {
                                gameMode = GameMode::Null;
                            }
                            else {
                                screen = Screen::Home;
                            }
                        }
                        else if (modeSelectButton.isBoardSizeButtonClicked(pos)) {
                            (modeSelectButton.boardSizeID += 1) %= nBoardSize;
                        }
                    }
                }
            }
            else if (screen == Screen::Playing) {
                if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        sf::Vector2f pos = window.mapPixelToCoords(mouse->position);

                        if (game.getBoard().isGameOver() >= 0) {
                            const auto center = window.getView().getCenter();
                            if (gamePageButton.getPlayAgainButton(center).contains(pos)) {
                                game.reset();
                            }
                            else if (gamePageButton.getResultModeButton(center).contains(pos)) {
                                screen = Screen::ModeSelect;
                                gameMode = GameMode::Null;
                            }
                            else if (gamePageButton.getResultHomeButton(center).contains(pos)) {
                                screen = Screen::Home;
                            }
                            continue;
                        }

                        if (gamePageButton.isBackButtonClick(pos)) {
                            screen = Screen::ModeSelect;
                            gameMode = GameMode::Null;
                        }
                        
                        else if (gamePageButton.isSaveGameButtonClick(pos)) {
                            saveSlotDialog.open(SaveSlotMode::Save);
                        }

                        else if (gamePageButton.isPassButtonClick(pos)) {
                            game.pass();
                        }

                        else if (gamePageButton.isUndoButtonClick(pos)) {
                            game.undo();
                        }

                        else if (gamePageButton.isRedoButtonClick(pos)) {
                            game.redo();
                        }

                        else if (gamePageButton.isResignButtonClick(pos)) {
                            pendingConfirmation = ConfirmKind::Resign;
                            confirmDialog.open(pendingConfirmation);
                        }

                        else if (gamePageButton.isResetButtonClick(pos)) {
                            pendingConfirmation = ConfirmKind::Reset;
                            confirmDialog.open(pendingConfirmation);
                        }

                        else {
                            ui.handleClick(window, mouse->position);
                        }
                    }
                }
            }
            
        }
        window.clear();
        window.draw(backgroundSprite);
        if (screen == Screen::Home) {
            drawHome(window, font, homeButton);
        }
        else if (screen == Screen::ModeSelect) {
            drawModeSelect(window, font, modeSelectButton);
        }
        else if (screen == Screen::Playing) {
            drawPlaying(window, ui, font, gamePageButton);
            if (!saveSlotDialog.isOpen() && !confirmDialog.isOpen()) {
                ui.drawHoverStone(window);
            }
        }
        saveSlotDialog.draw(window, font);
        confirmDialog.draw(window, font);
        window.display();
    }

    return 0;
}
