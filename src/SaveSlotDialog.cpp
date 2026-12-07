#include "SaveSlotDialog.h"
#include <filesystem>
#include <system_error>

namespace {
std::string slotPath(int index) {
    return "saves/slot" + std::to_string(index + 1) + ".save";
}
}

sf::FloatRect SaveSlotDialog::slotButton(int index) const {
    return {{420.f, 270.f + index * 80.f}, {440.f, 60.f}};
}

bool SaveSlotDialog::isOpen() const {
    return mode != SaveSlotMode::Closed;
}

void SaveSlotDialog::open(SaveSlotMode newMode) {
    mode = newMode;
    message = TextId::None;
    savedSlot = 0;
    slotStates = {};
    closeState = {};
}

bool SaveSlotDialog::handleClick(sf::Vector2f pos, Game& game) {
    if (!isOpen()) return false;
    if (closeButton.contains(pos)) {
        mode = SaveSlotMode::Closed;
        return false;
    }

    for (int i = 0; i < 3; ++i) {
        if (!slotButton(i).contains(pos)) continue;
        const std::string path = slotPath(i);

        if (mode == SaveSlotMode::Load) {
            if (!game.loadFromFile(path)) {
                message = TextId::LoadFailed;
                return false;
            }
            mode = SaveSlotMode::Closed;
            return true;
        }

        std::error_code error;
        std::filesystem::create_directories("saves", error);
        if (error || !game.saveToFile(path)) {
            message = TextId::SaveFailed;
        } else {
            message = TextId::SavedToSlot;
            savedSlot = i + 1;
        }
        return false;
    }
    return false;
}

bool SaveSlotDialog::handleEvent(
    const sf::Event& event, const sf::RenderWindow& window, Game& game
) {
    handleButtonsEvent(event, window, {
        {closeButton, closeState, isOpen()},
        {slotButton(0), slotStates[0], isOpen()},
        {slotButton(1), slotStates[1], isOpen()},
        {slotButton(2), slotStates[2], isOpen()}
    });
    if (closeState.clicked || slotStates[0].clicked ||
        slotStates[1].clicked || slotStates[2].clicked) {
        if (const auto* mouse = event.getIf<sf::Event::MouseButtonReleased>()) {
            return handleClick(window.mapPixelToCoords(mouse->position), game);
        }
    }
    return false;
}

void SaveSlotDialog::updateButtonStates(const sf::RenderWindow& window, bool enabled) {
    const bool active = enabled && isOpen();
    updateButtons(window, {
        {closeButton, closeState, active},
        {slotButton(0), slotStates[0], active},
        {slotButton(1), slotStates[1], active},
        {slotButton(2), slotStates[2], active}
    });
}

void SaveSlotDialog::draw(
    sf::RenderWindow& window, const sf::Font& font
) const {
    if (!isOpen()) return;

    const auto& view = window.getView();
    sf::RectangleShape overlay(view.getSize());
    overlay.setPosition(view.getCenter() - view.getSize() / 2.f);
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    sf::RectangleShape panel({520.f, 470.f});
    panel.setPosition({380.f, 180.f});
    panel.setFillColor(sf::Color(40, 50, 40));
    panel.setOutlineColor(sf::Color(220, 190, 120));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    drawText(window, font,
             mode == SaveSlotMode::Save ? tr(TextId::SaveGame) : tr(TextId::LoadGameTitle),
             32, {640.f, 220.f});

    for (int i = 0; i < 3; ++i) {
        std::string label = tr(TextId::SlotLabel, std::to_string(i + 1))
                          + ": slot" + std::to_string(i + 1) + ".save";
        std::error_code error;
        const bool exists = std::filesystem::exists(slotPath(i), error);
        if (error) label += tr(TextId::SlotUnavailable);
        else if (!exists) label += tr(TextId::SlotEmpty);
        drawButton(window, font, slotButton(i), label, false, slotStates[i]);
    }

    drawButton(window, font, closeButton, tr(TextId::Close), false, closeState);
    drawText(window, font, tr(message, std::to_string(savedSlot)), 18,
             {640.f, 615.f}, 472.f);
}
