#pragma once
#include "HomePage.h"
#include "screenState.h"

void drawHome(
    sf::RenderWindow& window,
    const sf::Font& font,
    const HomePageButton& homeButton
) {
    drawText(
        window, font, "GO GAME",
        60, {640.f, 180.f}
    );

    drawButton(
        window, font,
        homeButton.getModeButton(),
        "GAME MODE"
    );
}