#include <iostream>
#include <chrono>
#include <future>
#include <SFML/Audio.hpp>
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
#include "RuleDialog.h"
#include "SettingsDialog.h"

GameMode gameMode = GameMode::Null;
float BackgroundMusicVolume = 30.f;
float SoundEffectsVolume = 50.f;

int main() {
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        utf8(tr(TextId::GameTitle))
    );

    window.setFramerateLimit(FrameRate);

    sf::Music backgroundMusic;
    if (backgroundMusic.openFromFile("assets/sounds/music.wav")) {
        backgroundMusic.setLooping(true);
        backgroundMusic.setVolume(BackgroundMusicVolume);
        backgroundMusic.play();
    } else {
        std::cerr << "Cannot load background music\n";
    }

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
    if (!font.openFromFile("assets/fonts/NotoSansCJK-Regular.ttc")) {
        std::cerr << "Cannot load font\n";
        return 1;
    }

    Screen screen = Screen::Home;

    Game game(9);
    BoardUI ui(game);

    sf::SoundBuffer placeStoneBuffer;
    const bool placeStoneSoundLoaded =
        placeStoneBuffer.loadFromFile("assets/sounds/place-stone-01.wav");
    if (!placeStoneSoundLoaded) {
        std::cerr << "Cannot load stone placement sound\n";
    }
    sf::Sound placeStoneSound(placeStoneBuffer);

    sf::SoundBuffer captureBuffer;
    const bool captureSoundLoaded =
        captureBuffer.loadFromFile("assets/sounds/capture.wav");
    if (!captureSoundLoaded) {
        std::cerr << "Cannot load capture sound\n";
    }
    sf::Sound captureSound(captureBuffer);

    const auto playMoveSounds = [&](int capturedBefore) {
        if (placeStoneSoundLoaded) {
            placeStoneSound.setVolume(SoundEffectsVolume);
            placeStoneSound.play();
        }
        const Board& board = game.getBoard();
        if (captureSoundLoaded &&
            board.blackCaptured + board.whiteCaptured > capturedBefore) {
            captureSound.setVolume(SoundEffectsVolume);
            captureSound.play();
        }
    };

    HomePageButton homeButton;
    ModeSelectButton modeSelectButton;
    GamePageButton gamePageButton;
    SaveSlotDialog saveSlotDialog;
    ConfirmDialog confirmDialog;
    RuleDialog ruleDialog;
    SettingsDialog settingsDialog;
    ButtonState ruleButtonState;
    ButtonState settingsButtonState;
    ConfirmKind pendingConfirmation = ConfirmKind::Closed;

    const auto ruleButtonBounds = [&]() -> sf::FloatRect {
        const auto& view = window.getView();
        return {view.getCenter() + view.getSize() / 2.f - sf::Vector2f{89.f, 89.f},
                {65.f, 65.f}};
    };

    const auto settingsButtonBounds = [&]() -> sf::FloatRect {
        const auto& view = window.getView();
        const auto topRight = view.getCenter() +
            sf::Vector2f{view.getSize().x / 2.f, -view.getSize().y / 2.f};
        return {topRight + sf::Vector2f{-89.f, 24.f}, {65.f, 65.f}};
    };

    const auto isAITurn = [&]() {
        return screen == Screen::Playing && game.isAITurn();
    };

    // The AI runs on a worker thread so the window keeps drawing and responding.
    // aiEngine is only used by that one worker (at most one search at a time).
    AI aiEngine;
    std::future<Cell> aiFuture;
    int aiStartedAtMove = -1;
    auto aiStartTime = std::chrono::steady_clock::now();
    // Minimum "thinking" time so very fast (Easy) moves do not appear instantly.
    const auto aiMinThinkTime = std::chrono::milliseconds(350);
    const auto aiThinking = [&]() { return aiFuture.valid(); };

    const auto buttonBindings = [&](bool blocked) -> std::vector<ButtonBinding> {
        const bool enabled = !blocked && !isAITurn() &&
            !confirmDialog.isOpen() && !saveSlotDialog.isOpen() &&
            !ruleDialog.isOpen() && !settingsDialog.isOpen();
        const bool homeEnabled = enabled && screen == Screen::Home;
        const bool modeEnabled = enabled && screen == Screen::ModeSelect;
        const bool markingDead = game.isMarkingDead();
        const bool gameEnabled = enabled && screen == Screen::Playing &&
            (game.getBoard().isGameOver() < 0 || markingDead);
        const bool resultEnabled = enabled && screen == Screen::Playing &&
            game.getBoard().isGameOver() >= 0 && !markingDead;
        const auto center = window.getView().getCenter();
        return {
            {settingsButtonBounds(), settingsButtonState,
             !blocked && !settingsDialog.isOpen() && !ruleDialog.isOpen() &&
             !confirmDialog.isOpen() && !saveSlotDialog.isOpen()},
            {ruleButtonBounds(), ruleButtonState,
             !blocked && !settingsDialog.isOpen() && !ruleDialog.isOpen() &&
             !confirmDialog.isOpen() && !saveSlotDialog.isOpen()},
            {homeButton.getModeButton(), homeButton.modeState, homeEnabled},
            {modeSelectButton.getBoardSizeButton(), modeSelectButton.boardSizeState, modeEnabled && gameMode != GameMode::AImode},
            {modeSelectButton.getTwoPlayersModeButton(), modeSelectButton.twoPlayersState, modeEnabled && gameMode == GameMode::Null},
            {modeSelectButton.getAIModeButton(), modeSelectButton.aiState, modeEnabled && gameMode == GameMode::Null},
            {modeSelectButton.getLoadGameButton(), modeSelectButton.loadGameState, modeEnabled && gameMode == GameMode::Null},
            {modeSelectButton.getEasyAIModeButton(), modeSelectButton.easyAIState, modeEnabled && gameMode == GameMode::AImode},
            {modeSelectButton.getMediumAIModeButton(), modeSelectButton.mediumAIState, modeEnabled && gameMode == GameMode::AImode},
            {modeSelectButton.getHardAIModeButton(), modeSelectButton.hardAIState, modeEnabled && gameMode == GameMode::AImode},
            {modeSelectButton.getHumanColorButton(), modeSelectButton.humanColorState, modeEnabled && gameMode == GameMode::AImode},
            {modeSelectButton.getBackButton(), modeSelectButton.backState, modeEnabled},
            {gamePageButton.getBackButton(), gamePageButton.backState, gameEnabled},
            {gamePageButton.getSaveGameButton(), gamePageButton.saveGameState, gameEnabled && !markingDead},
            {gamePageButton.getPassButton(), gamePageButton.passState, gameEnabled && !markingDead},
            {gamePageButton.getFinishButton(), gamePageButton.finishState, gameEnabled && markingDead},
            {gamePageButton.getUndoButton(), gamePageButton.undoState, gameEnabled && game.canUndo()},
            {gamePageButton.getRedoButton(), gamePageButton.redoState, gameEnabled && game.canRedo()},
            {gamePageButton.getResignButton(), gamePageButton.resignState, gameEnabled && !markingDead},
            {gamePageButton.getResetButton(), gamePageButton.resetState, gameEnabled},
            {gamePageButton.getPlayAgainButton(center), gamePageButton.playAgainState, resultEnabled},
            {gamePageButton.getResultModeButton(center), gamePageButton.resultModeState, resultEnabled},
            {gamePageButton.getResultHomeButton(center), gamePageButton.resultHomeState, resultEnabled}
        };
    };

    Language displayedLanguage = currentLanguage;
    while (window.isOpen()) {
        if (displayedLanguage != currentLanguage) {
            window.setTitle(utf8(tr(TextId::GameTitle)));
            if (ruleDialog.isOpen()) ruleDialog.open(font);
            displayedLanguage = currentLanguage;
        }
        bool blockInputThisFrame = false;
        if (screen == Screen::Playing) {
            game.captureNotification.updateRemainTime();
            game.captureNotification.updateNotice(game.getBoard());
        }
        const bool dialogOpen =
            saveSlotDialog.isOpen() || confirmDialog.isOpen() || ruleDialog.isOpen();
        if (aiThinking()) {
            blockInputThisFrame = true;
            const bool ready =
                aiFuture.wait_for(std::chrono::seconds(0)) == std::future_status::ready &&
                std::chrono::steady_clock::now() - aiStartTime >= aiMinThinkTime;
            // Apply the move once it is ready and no dialog is covering the board.
            if (ready && !dialogOpen) {
                const Cell move = aiFuture.get();   // makes aiFuture invalid again
                // Ignore the result if the game changed while the AI was thinking.
                if (isAITurn() && game.getCurrentMove() == aiStartedAtMove) {
                    const Board& board = game.getBoard();
                    const int capturedBefore = board.blackCaptured + board.whiteCaptured;
                    if (game.applyAIMove(move) == MoveResult::Success &&
                        game.getBoard().getLastMove().row >= 0) {
                        playMoveSounds(capturedBefore);
                    }
                }
            }
        }
        else if (isAITurn() && !dialogOpen) {
            blockInputThisFrame = true;
            const Board snapshot = game.getBoard();          // the worker gets its own copy
            const AIDifficulty level = game.currentDifficulty();
            aiStartedAtMove = game.getCurrentMove();
            aiStartTime = std::chrono::steady_clock::now();
            aiFuture = std::async(std::launch::async, [&aiEngine, snapshot, level]() {
                return Game::computeAIMove(aiEngine, snapshot, level);
            });
        }
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }
            if (isAITurn() || aiThinking()) {
                blockInputThisFrame = true;
            }

            handleButtonsEvent(*event, window, buttonBindings(blockInputThisFrame));

            if (settingsDialog.isOpen()) {
                blockInputThisFrame = true;
                settingsDialog.handleEvent(*event, window);
                continue;
            }
            if (settingsButtonState.clicked) {
                settingsDialog.open();
                blockInputThisFrame = true;
                continue;
            }

            if (ruleDialog.isOpen()) {
                blockInputThisFrame = true;
                ruleDialog.handleEvent(*event, window);
                continue;
            }
            if (ruleButtonState.clicked) {
                ruleDialog.open(font);
                blockInputThisFrame = true;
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
                const auto result = confirmDialog.handleEvent(*event, window);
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
                continue;
            }
            if (blockInputThisFrame) continue;

            if (saveSlotDialog.isOpen()) {
                if (saveSlotDialog.handleEvent(*event, window, game)) {
                    screen = Screen::Playing;
                }
                continue;
            }
            if (screen == Screen::Home) {
                if (const auto* mouse =
                        event->getIf<sf::Event::MouseButtonReleased>()) {

                    if (mouse->button == sf::Mouse::Button::Left) {
                        if (homeButton.modeState.clicked) {
                            screen = Screen::ModeSelect;
                            gameMode = GameMode::Null;
                        }
                    }
                }
            }
            else if (screen == Screen::ModeSelect) {
                if (const auto* mouse =
                        event->getIf<sf::Event::MouseButtonReleased>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        handleModeSelectRelease(modeSelectButton, game, screen, saveSlotDialog);
                    }
                }
            }
            else if (screen == Screen::Playing) {
                if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse->button == sf::Mouse::Button::Left &&
                        (game.getBoard().isGameOver() < 0 || game.isMarkingDead()) &&
                        window.hasFocus()) {
                        const auto pos = window.mapPixelToCoords(mouse->position);
                        const bool overButton = settingsButtonBounds().contains(pos) ||
                            ruleButtonBounds().contains(pos) ||
                            gamePageButton.isBackButtonClick(pos) ||
                            (game.isMarkingDead() &&
                             gamePageButton.getFinishButton().contains(pos)) ||
                            gamePageButton.isSaveGameButtonClick(pos) ||
                            gamePageButton.isPassButtonClick(pos) ||
                            gamePageButton.isUndoButtonClick(pos) ||
                            gamePageButton.isRedoButtonClick(pos) ||
                            gamePageButton.isResignButtonClick(pos) ||
                            gamePageButton.isResetButtonClick(pos);
                        const Board& board = game.getBoard();
                        const int capturedBefore = board.blackCaptured + board.whiteCaptured;
                        if (!overButton &&
                            ui.handleClick(window, mouse->position) == MoveResult::Success &&
                            !game.isMarkingDead()) {
                            playMoveSounds(capturedBefore);
                        }
                    }
                }
                if (const auto* mouse = event->getIf<sf::Event::MouseButtonReleased>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        handleGamePageRelease(gamePageButton, game, screen, saveSlotDialog,
                                              confirmDialog, pendingConfirmation);
                    }
                }
            }
        }
        if (!window.isOpen()) break;
        updateButtons(window, buttonBindings(blockInputThisFrame));
        confirmDialog.updateButtonStates(window);
        saveSlotDialog.updateButtonStates(window, !confirmDialog.isOpen());
        ruleDialog.updateButtonStates(window);
        settingsDialog.updateButtonStates(window);
        if (settingsDialog.isOpen()) {
            backgroundMusic.setVolume(BackgroundMusicVolume);
            placeStoneSound.setVolume(SoundEffectsVolume);
            captureSound.setVolume(SoundEffectsVolume);
            updateUISoundEffectsVolume();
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
            if (!saveSlotDialog.isOpen() && !confirmDialog.isOpen() &&
                !ruleDialog.isOpen() && !settingsDialog.isOpen()) {
                ui.drawHoverStone(window);
            }
        }
        drawRuleButton(window, ruleButtonBounds(), ruleButtonState);
        drawSettingsButton(window, settingsButtonBounds(), settingsButtonState);
        saveSlotDialog.draw(window, font);
        confirmDialog.draw(window, font);
        ruleDialog.draw(window, font);
        settingsDialog.draw(window, font);
        window.display();
    }

    return 0;
}
