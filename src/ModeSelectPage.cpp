#pragma once 

#include <SFML/Graphics.hpp>
#include "ModeSelectPage.h"
#include "screenState.h"

void drawModeSelect(
    sf::RenderWindow& window,
    const sf::Font& font,
    const GameModeButton& gameModeButton
) {
    drawText(
        window, font, "SELECT GAME MODE",
        50, {640.f, 180.f}
    );

    drawButton(
        window, font,
        gameModeButton.getTwoPlayersModeButton(),
        "2 PLAYERS"
    );

    drawButton(
        window,
        font,
        gameModeButton.getBackButton(),
        "BACK"
    );
}