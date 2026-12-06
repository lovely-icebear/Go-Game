#include "ConfirmDialog.h"

sf::FloatRect ConfirmDialog::buttonBounds(
    int index, sf::Vector2f center
) const {
    constexpr float totalWidth = 460.f;
    return {{center.x - totalWidth / 2.f + index * 240.f, center.y + 40.f},
            {220.f, 60.f}};
}

bool ConfirmDialog::isOpen() const {
    return kind != ConfirmKind::Closed;
}

void ConfirmDialog::open(ConfirmKind newKind) {
    kind = newKind;
    buttonStates = {};
}

void ConfirmDialog::close() {
    kind = ConfirmKind::Closed;
    buttonStates = {};
}

ConfirmResult ConfirmDialog::handleClick(
    sf::Vector2f pos, sf::Vector2f center
) {
    if (!isOpen()) return ConfirmResult::None;

    for (int i = 0; i < 2; ++i) {
        if (!buttonBounds(i, center).contains(pos)) continue;
        close();
        return i == 0 ? ConfirmResult::Confirmed : ConfirmResult::Cancelled;
    }
    return ConfirmResult::None;
}

ConfirmResult ConfirmDialog::handleEvent(
    const sf::Event& event, const sf::RenderWindow& window
) {
    const auto center = window.getView().getCenter();
    handleButtonsEvent(event, window, {
        {buttonBounds(0, center), buttonStates[0], isOpen()},
        {buttonBounds(1, center), buttonStates[1], isOpen()}
    });
    if (buttonStates[0].clicked || buttonStates[1].clicked) {
        if (const auto* mouse = event.getIf<sf::Event::MouseButtonReleased>()) {
            return handleClick(window.mapPixelToCoords(mouse->position), center);
        }
    }
    return ConfirmResult::None;
}

void ConfirmDialog::updateButtonStates(const sf::RenderWindow& window) {
    const auto center = window.getView().getCenter();
    updateButtons(window, {
        {buttonBounds(0, center), buttonStates[0], isOpen()},
        {buttonBounds(1, center), buttonStates[1], isOpen()}
    });
}

void ConfirmDialog::draw(
    sf::RenderWindow& window, const sf::Font& font
) const {
    if (!isOpen()) return;

    const auto& view = window.getView();
    const sf::Vector2f center = view.getCenter();
    sf::RectangleShape overlay(view.getSize());
    overlay.setPosition(center - view.getSize() / 2.f);
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    sf::RectangleShape panel({760.f, 280.f});
    panel.setPosition(center - sf::Vector2f{380.f, 140.f});
    panel.setFillColor(sf::Color(40, 50, 40));
    panel.setOutlineColor(sf::Color(220, 190, 120));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    std::string title;
    std::string message;
    if (kind == ConfirmKind::Reset) {
        title = tr(TextId::ResetTitle);
        message = tr(TextId::ResetMessage);
    } else {
        title = tr(TextId::ResignTitle);
        message = tr(TextId::ResignMessage);
    }
    drawText(window, font, title, 32, center + sf::Vector2f{0.f, -90.f});
    drawText(window, font, message, 22, center + sf::Vector2f{0.f, -25.f}, 712.f);

    drawButton(window, font, buttonBounds(0, center), tr(TextId::Confirm), false, buttonStates[0]);
    drawButton(window, font, buttonBounds(1, center), tr(TextId::Cancel), false, buttonStates[1]);
}
