#include "SettingsDialog.h"
#include <cmath>
#include <stdexcept>

namespace {
const std::array<Language, 3> languageOptions{
    Language::English, Language::Vietnamese, Language::Chinese
};
const std::array<const char*, 3> languageNames{"English", "Tiếng Việt", "中文"};
const sf::Color gold(227, 185, 87);
const sf::Color cream(255, 239, 203);
const sf::Color selectedText(36, 51, 27);

sf::ConvexShape roundedRectangle(sf::FloatRect bounds) {
    constexpr std::size_t segments = 8;
    constexpr float radius = 10.f;
    constexpr float halfPi = 1.570796327f;
    const std::array<sf::Vector2f, 4> centers{{
        {bounds.size.x - radius, radius},
        {bounds.size.x - radius, bounds.size.y - radius},
        {radius, bounds.size.y - radius},
        {radius, radius}
    }};
    sf::ConvexShape shape(4 * (segments + 1));
    for (std::size_t corner = 0; corner < centers.size(); ++corner) {
        for (std::size_t point = 0; point <= segments; ++point) {
            const float angle = (static_cast<float>(corner) - 1.f) * halfPi +
                halfPi * static_cast<float>(point) / segments;
            shape.setPoint(corner * (segments + 1) + point,
                centers[corner] + sf::Vector2f{
                    radius * std::cos(angle), radius * std::sin(angle)});
        }
    }
    shape.setPosition(bounds.position);
    shape.setOutlineThickness(2.f);
    return shape;
}

void drawLanguageChoice(sf::RenderWindow& window, const sf::Font& font,
                        sf::FloatRect bounds, const char* label,
                        const ButtonState& state, bool selected) {
    auto shape = roundedRectangle(bounds);
    const bool pressed = state.pressed && state.hovered;
    if (selected) {
        shape.setFillColor(pressed ? sf::Color(203, 159, 63)
            : state.hovered ? sf::Color(240, 203, 118) : gold);
    } else {
        shape.setFillColor(state.hovered
            ? sf::Color(227, 185, 87, pressed ? 75 : 35)
            : sf::Color::Transparent);
    }
    shape.setOutlineColor(gold);
    window.draw(shape);

    sf::Text text(font, utf8(label), 22);
    text.setFillColor(selected ? selectedText : cream);
    const auto textBounds = text.getLocalBounds();
    text.setOrigin(textBounds.position + textBounds.size / 2.f);
    text.setPosition(bounds.getCenter());
    window.draw(text);
}

sf::Texture loadSettingsTexture(const char* path) {
    sf::Texture texture;
    if (!texture.loadFromFile(path)) {
        throw std::runtime_error(std::string("Cannot load settings texture: ") + path);
    }
    texture.setSmooth(true);
    return texture;
}
} // namespace

void drawSettingsButton(sf::RenderWindow& window, sf::FloatRect bounds,
                        const ButtonState& state) {
    static const sf::Texture texture = loadSettingsTexture("assets/ui/SettingButton.png");
    drawIconButton(window, bounds, texture, state);
}

sf::FloatRect SettingsDialog::panelBounds(const sf::RenderWindow& window) const {
    return {window.getView().getCenter() - sf::Vector2f{400.f, 300.f},
            {800.f, 600.f}};
}

sf::FloatRect SettingsDialog::backButtonBounds(const sf::RenderWindow& window) const {
    return {panelBounds(window).position + sf::Vector2f{72.f, 80.f}, {72.f, 36.f}};
}

sf::FloatRect SettingsDialog::languageButtonBounds(
    std::size_t index, const sf::RenderWindow& window
) const {
    return {panelBounds(window).position +
                sf::Vector2f{240.f + static_cast<float>(index) * 156.f, 140.f},
            {140.f, 48.f}};
}

std::vector<ButtonBinding> SettingsDialog::buttons(const sf::RenderWindow& window) {
    std::vector<ButtonBinding> bindings{
        {backButtonBounds(window), backState, opened}
    };
    for (std::size_t i = 0; i < languageOptions.size(); ++i) {
        bindings.push_back({languageButtonBounds(i, window), languageStates[i], opened});
    }
    return bindings;
}

void SettingsDialog::open() {
    opened = true;
    backState = {};
    languageStates = {};
}

void SettingsDialog::close() {
    opened = false;
    backState = {};
    languageStates = {};
}

void SettingsDialog::handleEvent(const sf::Event& event,
                                 const sf::RenderWindow& window) {
    if (!opened) return;
    handleButtonsEvent(event, window, buttons(window));
    if (backState.clicked) {
        close();
        return;
    }
    for (std::size_t i = 0; i < languageOptions.size(); ++i) {
        if (languageStates[i].clicked) currentLanguage = languageOptions[i];
    }
}

void SettingsDialog::updateButtonStates(const sf::RenderWindow& window) {
    updateButtons(window, buttons(window));
}

void SettingsDialog::draw(sf::RenderWindow& window, const sf::Font& font) const {
    if (!opened) return;
    static const sf::Texture texture = loadSettingsTexture("assets/ui/information-panel.png");
    const auto& view = window.getView();
    sf::RectangleShape overlay(view.getSize());
    overlay.setPosition(view.getCenter() - view.getSize() / 2.f);
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    const auto bounds = panelBounds(window);
    sf::RectangleShape panel(bounds.size);
    panel.setPosition(bounds.position);
    panel.setTexture(&texture);
    window.draw(panel);
    drawText(window, font, tr(TextId::Settings), 48,
             bounds.position + sf::Vector2f{bounds.size.x / 2.f, 100.f});
    drawBackButton(window, backButtonBounds(window), backState);

    drawText(window, font, tr(TextId::LanguageLabel), 24,
             bounds.position + sf::Vector2f{148.f, 164.f}, 152.f);
    for (std::size_t i = 0; i < languageOptions.size(); ++i) {
        const auto option = languageButtonBounds(i, window);
        drawLanguageChoice(window, font, option, languageNames[i], languageStates[i],
                           currentLanguage == languageOptions[i]);
    }
}
