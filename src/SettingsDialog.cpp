#include "SettingsDialog.h"
#include <stdexcept>

namespace {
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

void SettingsDialog::open() {
    opened = true;
    backState = {};
}

void SettingsDialog::close() {
    opened = false;
    backState = {};
}

void SettingsDialog::handleEvent(const sf::Event& event,
                                 const sf::RenderWindow& window) {
    if (!opened) return;
    handleButtonsEvent(event, window, {
        {backButtonBounds(window), backState, opened}
    });
    if (backState.clicked) close();
}

void SettingsDialog::updateButtonStates(const sf::RenderWindow& window) {
    updateButtons(window, {
        {backButtonBounds(window), backState, opened}
    });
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
    drawText(window, font, "Settings", 48,
             bounds.position + sf::Vector2f{bounds.size.x / 2.f, 100.f});
    drawBackButton(window, backButtonBounds(window), backState);
}
