#include <iostream>
#include <filesystem>
#include <system_error>
using namespace std;

#include "board.h"
#include "boardUI.h"
#include "screenState.h"
#include "ModeSelectPage.h"
#include "HomePage.h" 
#include "GamePage.h"
#include "SaveSlotPanel.h"
#include "game.h"

int main() {
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Go Game"
    );

    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("assets/fonts/DejaVuSans.ttf")) {
        std::cerr << "Cannot load font\n";
        return 1;
    }

    Screen screen = Screen::Home;
    auto gameMode = GameMode::TwoPlayer;

    Game game(9);
    BoardUI ui(game);

    HomePageButton homeButton;
    ModeSelectButton modeSelectButton;
    GamePageButton gamePageButton;
    SaveSlotPanel saveSlotPanel;

    while (window.isOpen()) {
        if (screen == Screen::Playing && !saveSlotPanel.isOpen()
            && game.getBoard().isGameOver() < 0) {
            if (game.getBoard().getTurn() == Turn::Black && game.blackPlayer.type == PlayerType::AI) {
                if (game.blackPlayer.difficulty == AIDifficulty::Easy) {
                    game.easyAI();
                }
            }
            else if (game.getBoard().getTurn() == Turn::White && game.whitePlayer.type == PlayerType::AI) {
                if (game.whitePlayer.difficulty == AIDifficulty::Easy) {
                    game.easyAI();
                }
            }
        }
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                continue;
            }

            if (saveSlotPanel.isOpen()) {
                if (const auto* mouse =
                        event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        const sf::Vector2f pos =
                            window.mapPixelToCoords(mouse->position);

                        if (saveSlotPanel.isCancelClicked(pos)) {
                            saveSlotPanel.close();
                        } else {
                            const int slot = saveSlotPanel.getClickedSlot(pos);
                            if (slot >= 0) {
                                const std::string path =
                                    SaveSlotPanel::getSlotPath(slot);

                                if (saveSlotPanel.isSaving()) {
                                    std::error_code error;
                                    std::filesystem::create_directories(
                                        std::filesystem::path(path).parent_path(),
                                        error
                                    );
                                    if (error) {
                                        saveSlotPanel.setMessage(
                                            "Cannot create save folder."
                                        );
                                    } else if (game.saveToFile(path)) {
                                        saveSlotPanel.refreshSlots();
                                        saveSlotPanel.setMessage(
                                            "Saved to slot "
                                            + std::to_string(slot + 1) + "."
                                        );
                                    } else {
                                        saveSlotPanel.setMessage("Save failed.");
                                    }
                                } else if (!saveSlotPanel.hasSave(slot)) {
                                    saveSlotPanel.setMessage("Slot is empty.");
                                } else if (game.loadFromFile(path)) {
                                    saveSlotPanel.close();
                                    screen = Screen::Playing;
                                } else {
                                    saveSlotPanel.setMessage("Load failed.");
                                }
                            }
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

                        if (modeSelectButton.isTwoPlayersModeButtonClicked(pos)) {
                            gameMode = GameMode::TwoPlayer;
                            game = Game(9);
                            setTwoPlayersMode(game);
                            screen = Screen::Playing;
                        }

                        if (modeSelectButton.isEasyAIModeButtonClicked(pos)) {
                            gameMode = GameMode::TwoPlayer;
                            game = Game(9);
                            setEasyAIMode(game);
                            screen = Screen::Playing;
                        }
                        
                        else if (modeSelectButton.isLoadGameButtonClicked(pos)) {
                            saveSlotPanel.open(SaveSlotPanel::Mode::Load);
                        }

                        else if (modeSelectButton.isBackButtonClicked(pos)) {
                            screen = Screen::Home;
                        }
                    }
                }
            }
            else if (screen == Screen::Playing) {
                const int result = game.getBoard().isGameOver();
                if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouse->button == sf::Mouse::Button::Left) {
                        sf::Vector2f pos = window.mapPixelToCoords(mouse->position);

                        if (gamePageButton.isBackButtonClick(pos)) {
                            screen = Screen::ModeSelect;
                        }
                        
                        else if (gamePageButton.isSaveGameButtonClick(pos)) {
                            saveSlotPanel.open(SaveSlotPanel::Mode::Save);
                        }

                        else if (result == 0 || result == 1) {
                            continue;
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
                            game.resign();
                        }

                        else if (gamePageButton.isResetButtonClick(pos)) {
                            game.reset();
                        }

                        else {
                            ui.handleClick(window, mouse->position);
                        }
                    }
                }
            }
            
        }
        window.clear(sf::Color(100, 150, 100));
        if (screen == Screen::Home) {
            drawHome(window, font, homeButton);
        }
        else if (screen == Screen::ModeSelect) {
            drawModeSelect(window, font, modeSelectButton);
        }
        else if (screen == Screen::Playing) {
            drawPlaying(window, ui, font, gamePageButton);
        }
        saveSlotPanel.draw(window, font);
        window.display();
    }

    return 0;
}
