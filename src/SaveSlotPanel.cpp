#include "SaveSlotPanel.h"
#include <filesystem>
#include <system_error>

void SaveSlotPanel::open(Mode selectedMode) {
    mode = selectedMode;
    message.clear();
    refreshSlots();
}

std::string SaveSlotPanel::getSlotPath(int slot) {
    return "saves/slot" + std::to_string(slot + 1) + ".save";
}

void SaveSlotPanel::refreshSlots() {
    for (int slot = 0; slot < 3; ++slot) {
        std::error_code error;
        occupied[slot] = std::filesystem::is_regular_file(
            getSlotPath(slot), error
        );
    }
}

int SaveSlotPanel::getClickedSlot(sf::Vector2f pos) const {
    for (int slot = 0; slot < 3; ++slot) {
        if (slotButtons[slot].contains(pos)) return slot;
    }
    return -1;
}

void SaveSlotPanel::draw(
    sf::RenderWindow& window,
    const sf::Font& font
) const {
    if (!isOpen()) return;

    const auto& view = window.getView();
    sf::RectangleShape overlay(view.getSize());
    overlay.setPosition(view.getCenter() - view.getSize() / 2.f);
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    sf::RectangleShape panel({400.f, 480.f});
    panel.setPosition({440.f, 140.f});
    panel.setFillColor(sf::Color(40, 50, 40));
    panel.setOutlineColor(sf::Color(220, 190, 120));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    drawText(window, font, isSaving() ? "SAVE GAME" : "LOAD GAME",
             32, {640.f, 185.f});
    if (isSaving()) {
        drawText(window, font, "Selecting a used slot overwrites it.",
                 16, {640.f, 220.f});
    }

    for (int slot = 0; slot < 3; ++slot) {
        const std::string label = "SLOT " + std::to_string(slot + 1)
            + (occupied[slot] ? " - SAVED" : " - EMPTY");
        drawButton(window, font, slotButtons[slot], label);
    }

    drawText(window, font, message, 18, {640.f, 500.f});
    drawButton(window, font, cancelButton, "CANCEL");
}
