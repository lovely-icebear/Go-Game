#include "screenState.h"

GameSession::GameSession(int n) : board(n), boardUI(board) {}

void drawText(
    sf::RenderWindow& window,
    const sf::Font& font,
    const std::string& str,
    unsigned int size,
    sf::Vector2f position
) {
    sf::Text text(font, str, size);
    text.setFillColor(sf::Color::White);

    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    });

    text.setPosition(position);
    window.draw(text);
}

void drawButton(
    sf::RenderWindow& window,
    const sf::Font& font,
    sf::FloatRect bounds,
    const std::string& label,
    bool selected
) {
    sf::RectangleShape button(bounds.size);
    button.setPosition(bounds.position);

    if (selected) {
        button.setFillColor(sf::Color(160, 120, 60));
    } else {
        button.setFillColor(sf::Color(60, 70, 60));
    }

    window.draw(button);

    drawText(
        window,
        font,
        label,
        24,
        bounds.getCenter()
    );
}