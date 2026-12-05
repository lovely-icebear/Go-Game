#pragma once

#include "screenState.h"

void drawRuleButton(sf::RenderWindow& window, sf::FloatRect bounds,
                    const ButtonState& state);

class RuleDialog {
private:
    bool opened = false;
    bool dragging = false;
    float scroll = 0.f;
    float contentHeight = 0.f;
    float dragOffset = 0.f;
    sf::String content;
    ButtonState closeState;

    const sf::FloatRect body{{76.f, 150.f}, {624.f, 350.f}};
    const sf::FloatRect track{{716.f, 150.f}, {16.f, 350.f}};
    const sf::FloatRect closeButton{{72.f, 80.f}, {72.f, 36.f}};

    sf::View panelView(const sf::RenderWindow& window) const;
    sf::FloatRect thumbBounds() const;
    float maxScroll() const;
    void scrollBy(float amount);
    std::vector<ButtonBinding> buttons();

public:
    bool isOpen() const { return opened; }
    void open(const sf::Font& font);
    void close();
    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void updateButtonStates(sf::RenderWindow& window);
    void draw(sf::RenderWindow& window, const sf::Font& font) const;
};
