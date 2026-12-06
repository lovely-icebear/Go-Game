#pragma once

#include "board.h"
#include "boardUI.h"
#include "Language.h"
#include <vector>


enum class Screen {
    Home,
    ModeSelect,
    Playing
};

struct ButtonState {
    bool hovered = false;
    bool pressed = false;
    bool clicked = false; // Valid only for the event currently being handled.
};

struct ButtonBinding {
    sf::FloatRect bounds;
    ButtonState& state;
    bool enabled = true;
};

void handleButtonsEvent(
    const sf::Event& event,
    const sf::RenderWindow& window,
    const std::vector<ButtonBinding>& buttons
);

void updateButtons(
    const sf::RenderWindow& window,
    const std::vector<ButtonBinding>& buttons
);

void updateUISoundEffectsVolume();

bool handleButtonEvent(
    const sf::Event& event,
    const sf::RenderWindow& window,
    const sf::FloatRect& bounds,
    ButtonState& state,
    bool enabled = true
);

void updateButtonState(
    const sf::RenderWindow& window,
    const sf::FloatRect& bounds,
    ButtonState& state,
    bool enabled = true
);

void drawText(
    sf::RenderWindow& window,
    const sf::Font& font,
    const std::string& str,
    unsigned int size,
    sf::Vector2f position,
    float maxWidth = 0.f
) ;

void drawButton(
    sf::RenderWindow& window,
    const sf::Font& font,
    sf::FloatRect bounds,
    const std::string& label,
    bool selected = false,
    const ButtonState& state = {}
) ;

void drawIconButton(sf::RenderWindow& window, sf::FloatRect bounds,
                    const sf::Texture& texture, const ButtonState& state = {});
void drawBackButton(sf::RenderWindow& window, sf::FloatRect bounds,
                    const ButtonState& state = {});
void drawUndoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled,
                    const ButtonState& state = {});
void drawRedoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled,
                    const ButtonState& state = {});
