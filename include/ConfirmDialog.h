#pragma once

#include "screenState.h"

enum class ConfirmKind { Closed, Reset, Resign };
enum class ConfirmResult { None, Confirmed, Cancelled };

class ConfirmDialog {
private:
    ConfirmKind kind = ConfirmKind::Closed;
    sf::FloatRect buttonBounds(int index, sf::Vector2f center) const;

public:
    bool isOpen() const;
    void open(ConfirmKind newKind);
    void close();
    ConfirmResult handleClick(sf::Vector2f pos, sf::Vector2f center);
    void draw(sf::RenderWindow& window, const sf::Font& font) const;
};
