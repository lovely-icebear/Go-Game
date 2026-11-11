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
        gamePageButton.getBackButton(),
        "BACK"
    );
    
    drawButton(
        window, font,
        gamePageButton.getUndoButton(),
        "Undo"
    );

    drawButton(
        window, font,
        gamePageButton.getRedoButton(),
        "Redo"
    );

    drawButton(
        window, font,
        gamePageButton.getResetButton(),
        "Reset"
    );

    drawText(
        window, font,
        gamePageButton.getCurrentPlayerName(ui),
        24,
        gamePageButton.getCurrentPlayerNamePosition()
    );

    // std::cout << ui.game.lastMoveState << ' ' << ui.game.noticeTime << '\n';
    // ui.game.noticeTime--;

    if (ui.game.noticeRemainTime > 0) {
        drawText (
            window, font,
            gamePageButton.getLastMoveStateName(ui),
            24,
            gamePageButton.getLastMoveStateNamePosition()
        );
        ui.game.noticeRemainTime--;
    }
}