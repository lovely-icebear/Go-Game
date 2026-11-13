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
}