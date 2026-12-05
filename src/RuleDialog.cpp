#include "RuleDialog.h"
#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace {
constexpr float panelWidth = 800.f;
constexpr float panelHeight = 600.f;
constexpr unsigned int textSize = 24;
const sf::Color cream(255, 239, 203);

sf::Texture loadRuleTexture(const char* path) {
    sf::Texture texture;
    if (!texture.loadFromFile(path)) {
        throw std::runtime_error(std::string("Cannot load rule texture: ") + path);
    }
    texture.setSmooth(true);
    return texture;
}

sf::String wrapRules(const sf::String& source, const sf::Font& font, float width) {
    sf::Text measure(font, "", textSize);
    sf::String result, line;
    std::size_t lastSpace = sf::String::InvalidPos;
    for (const auto character : source) {
        if (character == U'\r' || character == 0xFEFF) continue;
        if (character == U'\n') {
            result += line;
            result += U'\n';
            line.clear();
            lastSpace = sf::String::InvalidPos;
            continue;
        }
        line += character;
        if (character == U' ') lastSpace = line.getSize() - 1;
        measure.setString(line);
        if (measure.findCharacterPos(line.getSize()).x <= width ||
            line.getSize() < 2) continue;
        const auto split = lastSpace != sf::String::InvalidPos && lastSpace > 0
            ? lastSpace : line.getSize() - 1;
        result += line.substring(0, split);
        result += U'\n';
        line = line.substring(split + (line[split] == U' ' ? 1 : 0));
        lastSpace = sf::String::InvalidPos;
    }
    return result + line;
}
} // namespace

void drawRuleButton(sf::RenderWindow& window, sf::FloatRect bounds,
                    const ButtonState& state) {
    static const sf::Texture texture = loadRuleTexture("assets/ui/RulesButton-closed.png");
    drawIconButton(window, bounds, texture, state);
}

sf::View RuleDialog::panelView(const sf::RenderWindow& window) const {
    const float width = static_cast<float>(std::max(1u, window.getSize().x));
    const float height = static_cast<float>(std::max(1u, window.getSize().y));
    const sf::Vector2f size{panelWidth / width, panelHeight / height};
    sf::View view(sf::FloatRect{{0.f, 0.f}, {panelWidth, panelHeight}});
    view.setViewport({{(1.f - size.x) / 2.f, (1.f - size.y) / 2.f}, size});
    return view;
}

float RuleDialog::maxScroll() const {
    return std::max(0.f, contentHeight - body.size.y);
}

void RuleDialog::scrollBy(float amount) {
    scroll = std::clamp(scroll + amount, 0.f, maxScroll());
}

sf::FloatRect RuleDialog::thumbBounds() const {
    const float height = std::max(40.f,
        track.size.y * body.size.y / std::max(body.size.y, contentHeight));
    const float offset = maxScroll() > 0.f
        ? scroll / maxScroll() * (track.size.y - height) : 0.f;
    return {{track.position.x, track.position.y + offset}, {track.size.x, height}};
}

std::vector<ButtonBinding> RuleDialog::buttons() {
    return {
        {closeButton, closeState, opened}
    };
}

void RuleDialog::open(const sf::Font& font) {
    std::ifstream file("docs/Rule", std::ios::binary);
    std::string source;
    if (file) {
        source.assign(std::istreambuf_iterator<char>(file),
                      std::istreambuf_iterator<char>());
        if (file.bad()) source = "Cannot read docs/Rule.";
        else if (source.empty()) source = "No rules available in docs/Rule.";
    } else {
        source = "Cannot open docs/Rule.";
    }
    for (std::size_t pos = 0; (pos = source.find('\t', pos)) != std::string::npos;) {
        source.replace(pos, 1, "    ");
        pos += 4;
    }
    content = wrapRules(sf::String::fromUtf8(source.begin(), source.end()),
                        font, body.size.x);
    const sf::Text text(font, content, textSize);
    const auto bounds = text.getLocalBounds();
    contentHeight = bounds.position.y + bounds.size.y;
    scroll = 0.f;
    dragging = false;
    closeState = {};
    opened = true;
}

void RuleDialog::close() {
    opened = false;
    dragging = false;
    closeState = {};
}

void RuleDialog::handleEvent(const sf::Event& event, sf::RenderWindow& window) {
    if (!opened) return;
    const auto previous = window.getView();
    window.setView(panelView(window));
    handleButtonsEvent(event, window, buttons());

    const auto* key = event.getIf<sf::Event::KeyPressed>();
    if (closeState.clicked || (key && key->code == sf::Keyboard::Key::Escape)) {
        close();
    } else if (window.hasFocus() && !event.is<sf::Event::FocusLost>()) {
        if (const auto* wheel = event.getIf<sf::Event::MouseWheelScrolled>()) {
            const auto position = window.mapPixelToCoords(wheel->position);
            if (wheel->wheel == sf::Mouse::Wheel::Vertical &&
                sf::FloatRect{{0.f, 0.f}, {panelWidth, panelHeight}}.contains(position)) {
                scrollBy(-wheel->delta * 48.f);
            }
        }
        if (const auto* mouse = event.getIf<sf::Event::MouseButtonPressed>()) {
            const auto position = window.mapPixelToCoords(mouse->position);
            if (mouse->button == sf::Mouse::Button::Left &&
                maxScroll() > 0.f && track.contains(position)) {
                const auto thumb = thumbBounds();
                dragging = true;
                dragOffset = thumb.contains(position)
                    ? position.y - thumb.position.y : thumb.size.y / 2.f;
                scrollBy((position.y - track.position.y - dragOffset) /
                         (track.size.y - thumb.size.y) * maxScroll() - scroll);
            }
        }
        if (const auto* mouse = event.getIf<sf::Event::MouseMoved>()) {
            if (dragging) {
                const auto position = window.mapPixelToCoords(mouse->position);
                const auto thumb = thumbBounds();
                scrollBy((position.y - track.position.y - dragOffset) /
                         (track.size.y - thumb.size.y) * maxScroll() - scroll);
            }
        }
        if (const auto* mouse = event.getIf<sf::Event::MouseButtonReleased>()) {
            if (mouse->button == sf::Mouse::Button::Left) dragging = false;
        }
    } else {
        dragging = false;
    }
    window.setView(previous);
}

void RuleDialog::updateButtonStates(sf::RenderWindow& window) {
    if (!opened) return;
    const auto previous = window.getView();
    window.setView(panelView(window));
    updateButtons(window, buttons());
    if (!window.hasFocus() || !sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        dragging = false;
    }
    window.setView(previous);
}

void RuleDialog::draw(sf::RenderWindow& window, const sf::Font& font) const {
    if (!opened) return;
    static const sf::Texture texture = loadRuleTexture("assets/ui/information-panel.png");
    const auto previous = window.getView();
    sf::RectangleShape overlay(previous.getSize());
    overlay.setPosition(previous.getCenter() - previous.getSize() / 2.f);
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    const auto view = panelView(window);
    window.setView(view);
    sf::RectangleShape panel({panelWidth, panelHeight});
    panel.setTexture(&texture);
    window.draw(panel);
    drawText(window, font, "RULE", 48, {panelWidth / 2.f, 100.f});
    drawBackButton(window, closeButton, closeState);

    auto clipped = view;
    const auto viewport = view.getViewport();
    clipped.setScissor({
        {viewport.position.x + body.position.x / panelWidth * viewport.size.x,
         viewport.position.y + body.position.y / panelHeight * viewport.size.y},
        {body.size.x / panelWidth * viewport.size.x,
         body.size.y / panelHeight * viewport.size.y}
    });
    window.setView(clipped);
    sf::Text text(font, content, textSize);
    text.setFillColor(cream);
    text.setPosition(body.position - sf::Vector2f{0.f, scroll});
    window.draw(text);
    window.setView(view);

    if (maxScroll() > 0.f) {
        sf::RectangleShape rail(track.size);
        rail.setPosition(track.position);
        rail.setFillColor(sf::Color(55, 36, 20));
        window.draw(rail);
        const auto bounds = thumbBounds();
        sf::RectangleShape thumb(bounds.size);
        thumb.setPosition(bounds.position);
        thumb.setFillColor(dragging ? sf::Color(255, 225, 180) : sf::Color(210, 170, 95));
        window.draw(thumb);
    }
    window.setView(previous);
}
