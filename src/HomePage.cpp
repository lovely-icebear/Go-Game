#include "HomePage.h"

void drawHome(
    sf::RenderWindow& window,
    const sf::Font& font,
    const HomePageButton& homeButton
) {
    drawText(
        window, font, tr(TextId::GameTitle),
        60, {640.f, 180.f}
    );

    drawButton(
        window, font,
        homeButton.getModeButton(),
        tr(TextId::GameMode), false, homeButton.modeState
    );
}
