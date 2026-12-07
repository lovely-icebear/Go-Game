#include "screenState.h"
#include "constants.h"
#include <SFML/Audio.hpp>
#include <algorithm>
#include <stdexcept>

namespace {
struct UISoundEffect {
    sf::SoundBuffer buffer;
    bool loaded;
    sf::Sound sound;

    explicit UISoundEffect(const char* path)
        : loaded(buffer.loadFromFile(path)), sound(buffer) {}
};

UISoundEffect& clickEffect() {
    static UISoundEffect effect("assets/sounds/ui-click.wav");
    return effect;
}

UISoundEffect& hoverEffect() {
    static UISoundEffect effect("assets/sounds/ui-hover.wav");
    return effect;
}

void playUISoundEffect(UISoundEffect& effect) {
    if (!effect.loaded) return;
    effect.sound.setVolume(SoundEffectsVolume);
    effect.sound.play();
}
} // namespace

void updateUISoundEffectsVolume() {
    clickEffect().sound.setVolume(SoundEffectsVolume);
    hoverEffect().sound.setVolume(SoundEffectsVolume);
}

bool handleButtonEvent(
    const sf::Event& event,
    const sf::RenderWindow& window,
    const sf::FloatRect& bounds,
    ButtonState& state,
    bool enabled
) {
    if (!enabled || !window.hasFocus() || event.is<sf::Event::FocusLost>()) {
        state = {};
        return false;
    }

    if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mouse->button == sf::Mouse::Button::Left) {
            state.hovered = bounds.contains(window.mapPixelToCoords(mouse->position));
            state.pressed = state.hovered;
        }
    }

    if (const auto* mouse = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (mouse->button == sf::Mouse::Button::Left) {
            state.hovered = bounds.contains(window.mapPixelToCoords(mouse->position));
            const bool clicked = state.pressed && state.hovered;
            state.pressed = false;
            if (clicked) playUISoundEffect(clickEffect());
            return clicked;
        }
    }

    return false;
}

void updateButtonState(
    const sf::RenderWindow& window,
    const sf::FloatRect& bounds,
    ButtonState& state,
    bool enabled
) {
    if (!enabled || !window.hasFocus()) {
        state = {};
        return;
    }

    const auto mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    const bool wasHovered = state.hovered;
    state.hovered = bounds.contains(mousePos);
    if (state.hovered && !wasHovered) playUISoundEffect(hoverEffect());
    if (!sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        state.pressed = false;
    }
}

void handleButtonsEvent(
    const sf::Event& event,
    const sf::RenderWindow& window,
    const std::vector<ButtonBinding>& buttons
) {
    for (const auto& button : buttons) {
        button.state.clicked = handleButtonEvent(
            event, window, button.bounds, button.state, button.enabled);
    }
}

void updateButtons(
    const sf::RenderWindow& window,
    const std::vector<ButtonBinding>& buttons
) {
    for (const auto& button : buttons) {
        updateButtonState(window, button.bounds, button.state, button.enabled);
    }
}

void drawText(
    sf::RenderWindow& window,
    const sf::Font& font,
    const std::string& str,
    unsigned int size,
    sf::Vector2f position,
    float maxWidth
) {
    sf::Text text(font, utf8(str), size);
    text.setFillColor(sf::Color::White);

    sf::FloatRect bounds = text.getLocalBounds();
    if (maxWidth > 0.f && bounds.size.x > maxWidth) {
        const float scale = maxWidth / bounds.size.x;
        text.setScale({scale, scale});
    }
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
    bool selected,
    const ButtonState& state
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

    const bool pressed = state.pressed && state.hovered;
    if (pressed) bounds.position.y += 2.f;
    else if (state.hovered) bounds.position.y -= 2.f;

    sf::RectangleShape button(bounds.size);
    button.setPosition(bounds.position);
    button.setTexture(&texture);

    if (pressed) {
        button.setFillColor(sf::Color(200, 200, 200));
    } else if (selected) {
        button.setFillColor(sf::Color(255, 225, 180));
    } else {
        button.setFillColor(sf::Color::White);
    }

    window.draw(button);
    if (state.hovered && !pressed) {
        sf::RectangleShape highlight = button;
        highlight.setFillColor(sf::Color(48, 48, 48));
        window.draw(highlight, sf::BlendAdd);
    }

    drawText(
        window,
        font,
        label,
        24,
        bounds.getCenter(),
        bounds.size.x - 48.f
    );
}

void drawIconButton(sf::RenderWindow& window, sf::FloatRect bounds,
                    const sf::Texture& texture, const ButtonState& state) {
    const bool pressed = state.pressed && state.hovered;
    if (pressed) bounds.position.y += 2.f;
    else if (state.hovered) bounds.position.y -= 2.f;

    sf::Sprite icon(texture);
    const auto size = texture.getSize();
    const float scale = std::min(bounds.size.x / size.x, bounds.size.y / size.y);
    icon.setScale({scale, scale});
    icon.setOrigin({size.x / 2.f, size.y / 2.f});
    icon.setPosition(bounds.getCenter());
    if (pressed) icon.setColor(sf::Color(200, 200, 200));
    window.draw(icon);
    if (state.hovered && !pressed) {
        sf::Sprite highlight = icon;
        highlight.setColor(sf::Color(48, 48, 48));
        window.draw(highlight, sf::BlendAdd);
    }
}

void drawBackButton(sf::RenderWindow& window, sf::FloatRect bounds,
                    const ButtonState& state) {
    static const sf::Texture texture = [] {
        sf::Texture result;
        if (!result.loadFromFile("assets/ui/BackButton.png")) {
            throw std::runtime_error("Cannot load back button texture");
        }
        result.setSmooth(true);
        return result;
    }();

    drawIconButton(window, bounds, texture, state);
}

namespace {
sf::Texture loadIconTexture(const char* path) {
    sf::Texture texture;
    if (!texture.loadFromFile(path)) {
        throw std::runtime_error(std::string("Cannot load button texture: ") + path);
    }
    texture.setSmooth(true);
    return texture;
}
} // namespace

// Textures are loaded once (static) instead of from disk on every frame.
void drawUndoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled,
                    const ButtonState& state) {
    static const sf::Texture enabledTexture = loadIconTexture("assets/ui/UndoButton.png");
    static const sf::Texture disabledTexture = loadIconTexture("assets/ui/UndoButtonDisabled.png");
    drawIconButton(window, bounds, enabled ? enabledTexture : disabledTexture,
                   enabled ? state : ButtonState{});
}

void drawRedoButton(sf::RenderWindow& window, sf::FloatRect bounds, bool enabled,
                    const ButtonState& state) {
    static const sf::Texture enabledTexture = loadIconTexture("assets/ui/RedoButton.png");
    static const sf::Texture disabledTexture = loadIconTexture("assets/ui/RedoButtonDisabled.png");
    drawIconButton(window, bounds, enabled ? enabledTexture : disabledTexture,
                   enabled ? state : ButtonState{});
}
