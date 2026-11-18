#pragma once
#include "screenState.h"
#include <string>

enum class SaveSlotMode { Closed, Save, Load };

class SaveSlotDialog {
private:
    SaveSlotMode mode = SaveSlotMode::Closed;
    std::string message;
    sf::FloatRect slotButton(int index) const;
    sf::FloatRect closeButton{{490.f, 520.f}, {300.f, 60.f}};

public:
    bool isOpen() const;
    void open(SaveSlotMode newMode);
    // Returns true only when a game was loaded successfully.
    bool handleClick(sf::Vector2f pos, Game& game);
    void draw(sf::RenderWindow& window, const sf::Font& font) const;
};
