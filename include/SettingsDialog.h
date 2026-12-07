#pragma once

#include "screenState.h"
#include <array>
#include <optional>

void drawSettingsButton(sf::RenderWindow& window, sf::FloatRect bounds,
                        const ButtonState& state);

class SettingsDialog {
private:
    bool opened = false;
    std::optional<std::size_t> draggingVolume;
    ButtonState backState;
    std::array<ButtonState, 3> languageStates{};
    sf::FloatRect panelBounds(const sf::RenderWindow& window) const;
    sf::FloatRect backButtonBounds(const sf::RenderWindow& window) const;
    sf::FloatRect languageButtonBounds(std::size_t index,
                                       const sf::RenderWindow& window) const;
    sf::FloatRect volumeTrackBounds(std::size_t index, const sf::RenderWindow& window) const;
    sf::FloatRect volumeThumbBounds(std::size_t index, const sf::RenderWindow& window) const;
    void updateVolumeFromMouse(std::size_t index, sf::Vector2f position,
                               const sf::RenderWindow& window);
    std::vector<ButtonBinding> buttons(const sf::RenderWindow& window);

public:
    bool isOpen() const { return opened; }
    void open();
    void close();
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void updateButtonStates(const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window, const sf::Font& font) const;
};
