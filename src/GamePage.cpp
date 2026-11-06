#pragma once
#include "HomePage.h"
#include "boardUI.h"

void drawPlaying(
    sf::RenderWindow& window,
    const BoardUI& ui
) {
    ui.draw(window);
}