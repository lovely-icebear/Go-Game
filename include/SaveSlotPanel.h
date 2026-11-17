#pragma once
#include <array>
#include <string>
#include "screenState.h"

class SaveSlotPanel {
public:
    enum class Mode { Closed, Save, Load };

    void open(Mode mode);
    void close() { mode = Mode::Closed; }
    bool isOpen() const { return mode != Mode::Closed; }
    bool isSaving() const { return mode == Mode::Save; }

    int getClickedSlot(sf::Vector2f pos) const;
    bool isCancelClicked(sf::Vector2f pos) const {
        return cancelButton.contains(pos);
    }

    static std::string getSlotPath(int slot);
    bool hasSave(int slot) const { return occupied[slot]; }
    void refreshSlots();
    void setMessage(const std::string& text) { message = text; }

    void draw(sf::RenderWindow& window, const sf::Font& font) const;

private:
    Mode mode = Mode::Closed;
    std::string message;
    std::array<bool, 3> occupied{};
    std::array<sf::FloatRect, 3> slotButtons{{
        {{490.f, 245.f}, {300.f, 60.f}},
        {{490.f, 325.f}, {300.f, 60.f}},
        {{490.f, 405.f}, {300.f, 60.f}}
    }};
    sf::FloatRect cancelButton{{490.f, 535.f}, {300.f, 60.f}};
};
