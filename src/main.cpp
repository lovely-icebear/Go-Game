#include <iostream>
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
        if (screen != Screen::Playing || game.getBoard().isGameOver() >= 0) return false;
        const auto& player = game.getBoard().getTurn() == Turn::Black
            ? game.blackPlayer : game.whitePlayer;
        return player.type == PlayerType::AI;
    };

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
        if (screen == Screen::Playing && !saveSlotDialog.isOpen() &&
            !confirmDialog.isOpen() && !ruleDialog.isOpen() &&
            !settingsDialog.isOpen() && game.getBoard().isGameOver() < 0) {
            const PlayerConfig& player = game.getBoard().getTurn() == Turn::Black
                ? game.blackPlayer : game.whitePlayer;
            if (player.type == PlayerType::AI) {
                blockInputThisFrame = true;
                const Board& board = game.getBoard();
                const int capturedBefore = board.blackCaptured + board.whiteCaptured;
                if (game.aiMove() == MoveResult::Success &&
                    game.getBoard().getLastMove().row >= 0) {
                    playMoveSounds(capturedBefore);
                }
            }
        }
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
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
                        if (gameMode == GameMode::Null) {
                            if (modeSelectButton.twoPlayersState.clicked) {
                                gameMode = GameMode::TwoPlayer;
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setTwoPlayersMode(game);
                                screen = Screen::Playing;
                            }
                            else if (modeSelectButton.aiState.clicked) {
                                gameMode = GameMode::AImode;
                            }
                            else if (modeSelectButton.loadGameState.clicked) {
                            saveSlotDialog.open(SaveSlotMode::Load);
                            }
                        }
                        else if (gameMode == GameMode::AImode) {
                            if (modeSelectButton.humanColorState.clicked) {
                                modeSelectButton.humanColor =
                                    modeSelectButton.humanColor == Turn::Black ? Turn::White : Turn::Black;
                            }
                            else if (modeSelectButton.easyAIState.clicked) {
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setEasyAIMode(game, modeSelectButton.humanColor);
                                screen = Screen::Playing;
                            }
                            
                            else if (modeSelectButton.mediumAIState.clicked) {
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setMediumAIMode(game, modeSelectButton.humanColor);
                                screen = Screen::Playing;
                            }

                            else if (modeSelectButton.hardAIState.clicked) {
                                game = Game(boardSize[modeSelectButton.boardSizeID]);
                                setHardAIMode(game, modeSelectButton.humanColor);
                                screen = Screen::Playing;
                            }
                        }
                        if (modeSelectButton.backState.clicked) {
                            if (gameMode == GameMode::AImode) {
                                gameMode = GameMode::Null;
                            }
                            else {
                                screen = Screen::Home;
                            }
                        }
                        else if (modeSelectButton.boardSizeState.clicked) {
                            (modeSelectButton.boardSizeID += 1) %= nBoardSize;
                        }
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
                        if (game.getBoard().isGameOver() >= 0 && !game.isMarkingDead()) {
                            if (gamePageButton.playAgainState.clicked) {
                                game.reset();
                            }
                            else if (gamePageButton.resultModeState.clicked) {
                                screen = Screen::ModeSelect;
                                gameMode = GameMode::Null;
                            }
                            else if (gamePageButton.resultHomeState.clicked) {
                                screen = Screen::Home;
                            }
                            continue;
                        }

                        if (gamePageButton.backState.clicked) {
                            screen = Screen::ModeSelect;
                            gameMode = GameMode::Null;
                        }
                        
                        else if (gamePageButton.saveGameState.clicked) {
                            saveSlotDialog.open(SaveSlotMode::Save);
                        }

                        else if (gamePageButton.finishState.clicked) {
                            game.confirmDead();
                        }

                        else if (gamePageButton.passState.clicked) {
                            game.pass();
                        }

                        else if (gamePageButton.undoState.clicked) {
                            game.undo();
                        }

                        else if (gamePageButton.redoState.clicked) {
                            game.redo();
                        }

                        else if (gamePageButton.resignState.clicked) {
                            pendingConfirmation = ConfirmKind::Resign;
                            confirmDialog.open(pendingConfirmation);
                        }

                        else if (gamePageButton.resetState.clicked) {
                            pendingConfirmation = ConfirmKind::Reset;
                            confirmDialog.open(pendingConfirmation);
                        }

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
