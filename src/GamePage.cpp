#include "GamePage.h"
#include <iostream>

void drawPlaying(
    sf::RenderWindow& window,
    const BoardUI& ui,
    const sf::Font& font,
    GamePageButton& gamePageButton
) {
    ui.draw(window);

    drawButton(
        window, font,
        gamePageButton.getPassButton(),
        "PASS"
    );

    drawButton(
        window, font,
        gamePageButton.getBackButton(),
        "BACK"
    );
    
    drawButton(
        window, font,
        gamePageButton.getUndoButton(),
        "UNDO"
    );

    drawButton(
        window, font,
        gamePageButton.getRedoButton(),
        "REDO"
    );

    drawButton(
        window, font,
        gamePageButton.getResignButton(),
        "RESIGN"
    );

    drawButton(
        window, font,
        gamePageButton.getResetButton(),
        "RESET"
    );

    drawText(
        window, font,
        gamePageButton.getCurrentPlayerName(ui),
        24,
        gamePageButton.getCurrentPlayerNamePosition()
    );

    if (ui.game.noticeRemainTime > 0) {
        drawText (
            window, font,
            gamePageButton.getLastMoveStateName(ui),
            24,
            gamePageButton.getLastMoveStateNamePosition()
        );
        ui.game.noticeRemainTime--;
    }

    if (ui.game.captureNotification.getNotice().first != -1) {
        auto noticeType = ui.game.captureNotification.getNotice();
        std::string notice = (noticeType.first == 1 ? "Black" : "White") + std::string(" captures ") + std::to_string(noticeType.second) + std::string(noticeType.second == 1 ? " stone!" : " stones!"); 
        drawText(
            window, font,
            notice,
            24,
            {gamePageButton.getCurrentPlayerNamePosition().x, gamePageButton.getCurrentPlayerNamePosition().y - 35.f}
        );
        ui.game.captureNotification.updateRemainTime();
    }

    drawButton(
        window, font,
        gamePageButton.getSaveGameButton(),
        "Save Game"
    );
    drawGameResultPanel(window, font, ui.game.getBoard(), gamePageButton);
}

void drawGameResultPanel(
    sf::RenderWindow& window,
    const sf::Font& font,
    const Board& board,
    const GamePageButton& gamePageButton
) {
    const int result = board.isGameOver();
    if (result != 0 && result != 1) return;

    const sf::Vector2f center = window.getView().getCenter();
    const sf::Vector2f viewSize = window.getView().getSize();

    sf::RectangleShape overlay(viewSize);
    overlay.setPosition(center - viewSize / 2.f);
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    sf::RectangleShape panel({600.f, 300.f});
    panel.setPosition(center - sf::Vector2f{300.f, 150.f});
    panel.setFillColor(sf::Color(40, 50, 40));
    panel.setOutlineColor(sf::Color(220, 190, 120));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    drawText(window, font, "GAME OVER",
             30, center + sf::Vector2f{0.f, -100.f});
    drawText(window, font,
             result == 0 ? "Winner: Black" : "Winner: White",
             24, center + sf::Vector2f{0.f, -45.f});
    drawText(window, font,
             result == 0 ? "Loser: White" : "Loser: Black",
             24, center);

    drawButton(window, font, gamePageButton.getPlayAgainButton(center), "PLAY AGAIN");
    drawButton(window, font, gamePageButton.getResultModeButton(center), "GAME MODE");
    drawButton(window, font, gamePageButton.getResultHomeButton(center), "HOME");
}
