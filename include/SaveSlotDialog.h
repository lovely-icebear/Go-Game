#pragma once
#include "screenState.h"
#include <string>
#include <array>

enum class SaveSlotMode { Closed, Save, Load };

class SaveSlotDialog {
private:
    SaveSlotMode mode = SaveSlotMode::Closed;
    TextId message = TextId::None;
    int savedSlot = 0;
    std::array<ButtonState, 3> slotStates{};
    ButtonState closeState;
    sf::FloatRect slotButton(int index) const;
    sf::FloatRect closeButton{{490.f, 520.f}, {300.f, 60.f}};

public:
    bool isOpen() const;
    void open(SaveSlotMode newMode);
    // Returns true only when a game was loaded successfully.
    bool handleClick(sf::Vector2f pos, Game& game);
    bool handleEvent(const sf::Event& event, const sf::RenderWindow& window, Game& game);
    void updateButtonStates(const sf::RenderWindow& window, bool enabled = true);
    void draw(sf::RenderWindow& window, const sf::Font& font) const;
};
