#pragma once 

#include <SFML/Graphics.hpp>
#include "ModeSelectPage.h"
#include "screenState.h"

void drawModeSelect(
    sf::RenderWindow& window,
    const sf::Font& font,
    const ModeSelectButton& modeSelectButton
) {
    drawText(
        window, font, "SELECT GAME MODE",
        50, {640.f, 180.f}
    );

    drawButton(
        window, font,
        modeSelectButton.getTwoPlayersModeButton(),
        "2 PLAYERS"
    );

    drawButton(
        window,
        font,
        modeSelectButton.getBackButton(),
        "BACK"
    );
}