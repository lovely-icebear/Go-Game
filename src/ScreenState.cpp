#include "screenState.h"
#include <algorithm>
#include <stdexcept>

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
    static const sf::Texture texture = [] {
        sf::Texture result;
        if (!result.loadFromFile(
                "assets/ui/button-walnut.png", false,
                sf::IntRect{{90, 160}, {1592, 595}})) {
            throw std::runtime_error("Cannot load button texture");
        }
        result.setSmooth(true);
        return result;
    }();

    sf::RectangleShape button(bounds.size);
    button.setPosition(bounds.position);
    button.setTexture(&texture);

    if (selected) {
        button.setFillColor(sf::Color(255, 225, 180));
    } else {
        button.setFillColor(sf::Color::White);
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

void drawBackButton(sf::RenderWindow& window, sf::FloatRect bounds) {
    static const sf::Texture texture = [] {
        sf::Texture result;
        if (!result.loadFromFile("assets/ui/button-back-wood-stylized.png")) {
            throw std::runtime_error("Cannot load back button texture");
        }
        result.setSmooth(true);
        return result;
    }();

    sf::Sprite arrow(texture);
    const auto size = texture.getSize();
    const float scale = std::min(bounds.size.x / size.x, bounds.size.y / size.y);
    arrow.setScale({scale, scale});
    arrow.setOrigin({size.x / 2.f, size.y / 2.f});
    arrow.setPosition(bounds.getCenter());
    window.draw(arrow);
}

void drawUndoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled) {
    sf::Texture texture;
    if (!enabled) {
        if (!texture.loadFromFile("assets/ui/UndoButtonDisabled.png")) {
            throw std::runtime_error("Cannot load undo button texture");
        }
    } else {
        if (!texture.loadFromFile("assets/ui/UndoButton.png")) {
            throw std::runtime_error("Cannot load undo button texture");
        }
    }

    sf::Sprite arrow(texture);
    const auto size = texture.getSize();
    const float scale = std::min(bounds.size.x / size.x, bounds.size.y / size.y);
    arrow.setScale({scale, scale});
    arrow.setOrigin({size.x / 2.f, size.y / 2.f});
    arrow.setPosition(bounds.getCenter());
    window.draw(arrow);
}

void drawRedoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled) {
    sf::Texture texture;
    if (!enabled) {
        if (!texture.loadFromFile("assets/ui/RedoButtonDisabled.png")) {
            throw std::runtime_error("Cannot load redo button texture");
        }
    } else {
        if (!texture.loadFromFile("assets/ui/RedoButton.png")) {
            throw std::runtime_error("Cannot load redo button texture");
        }
    }

    sf::Sprite arrow(texture);
    const auto size = texture.getSize();
    const float scale = std::min(bounds.size.x / size.x, bounds.size.y / size.y);
    arrow.setScale({scale, scale});
    arrow.setOrigin({size.x / 2.f, size.y / 2.f});
    arrow.setPosition(bounds.getCenter());
    window.draw(arrow);
}