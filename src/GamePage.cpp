#include "GamePage.h"
#include "boardUI.h"
#include "screenState.h"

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

    // drawText(
    //     window, font,
    //     gamePageButton.getCurrentPlayerName(),
    //     24,
    //     gamePageButton.getCurrentPlayerNamePosition()
    // )
}