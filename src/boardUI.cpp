#include "boardUI.h"

BoardUI::BoardUI(Game& g) : game(g) {
    if (!font.openFromFile("assets/fonts/NotoSansCJK-Regular.ttc")) {
        throw std::runtime_error("Cannot load font");
    }
    if (!boardTexture.loadFromFile("assets/boards/kaya-wood.png")) {
        throw std::runtime_error("Cannot load board texture");
    }
    boardTexture.setSmooth(true);

    // Load the stone regions without the transparent image margins.
    if (!blackStoneTexture.loadFromFile(
            "assets/stones/black.png", false,
            sf::IntRect{{120, 123}, {1005, 1017}})) {
        throw std::runtime_error("Cannot load black stone texture");
    }
    if (!whiteStoneTexture.loadFromFile(
            "assets/stones/white.png", false,
            sf::IntRect{{128, 140}, {982, 1000}})) {
        throw std::runtime_error("Cannot load white stone texture");
    }
    blackStoneTexture.setSmooth(true);
    whiteStoneTexture.setSmooth(true);
}

void BoardUI::draw(sf::RenderWindow& window) const {
    int n = game.getBoard().getSize();

    if (n < 2) return;

    // Automatically calculate spacing
    float step = (BOARD_SIZE - 2 * PADDING) / (n - 1);

    // Automatically calculate stone radius
    float radius = std::min(step * 0.42f, PADDING - 2.f);

    // Board background
    sf::RectangleShape background(
        {BOARD_SIZE, BOARD_SIZE}
    );

    background.setPosition({X, Y});
    background.setTexture(&boardTexture);
    window.draw(background);

    // Grid
    for (int i = 0; i < n; i++) {
        float x = X + PADDING + i * step;
        float y = Y + PADDING + i * step;

        sf::RectangleShape vertical(
            {LINE_WIDTH, BOARD_SIZE - 2 * PADDING}
        );

        vertical.setPosition({
            x - LINE_WIDTH / 2,
            Y + PADDING
        });

        vertical.setFillColor(sf::Color::Black);
        window.draw(vertical);

        sf::RectangleShape horizontal(
            {BOARD_SIZE - 2 * PADDING, LINE_WIDTH}
        );

        horizontal.setPosition({
            X + PADDING,
            y - LINE_WIDTH / 2
        });

        horizontal.setFillColor(sf::Color::Black);
        window.draw(horizontal);
    }

    // Row and column labels
    auto drawLabel = [&](const std::string& value, sf::Vector2f position) {
        sf::Text label(font, value, 18);
        label.setFillColor(sf::Color::White);
        const auto bounds = label.getLocalBounds();
        label.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
        });
        label.setPosition(position);
        window.draw(label);
    };

    for (int i = 0; i < n; ++i) {
        drawLabel(
            std::string(1, static_cast<char>('A' + i)),
            {X + PADDING + i * step, Y - 16.f}
        );
        drawLabel(
            std::to_string(i + 1),
            {X - 16.f, Y + PADDING + i * step}
        );
    }

    // Hoshi points
    const int r = 4.f;
    if (n == 9) {
        for (int i = 2; i <= 6; i += 4) {
            for (int j = 2; j <= 6; j += 4) {
                sf::CircleShape hoshi(r);
                hoshi.setOrigin({r, r});
                hoshi.setPosition({
                    X + PADDING + j * step,
                    Y + PADDING + i * step
                });
                hoshi.setFillColor(sf::Color::Black);
                window.draw(hoshi);
            }
        }
        sf::CircleShape hoshi(r);
        hoshi.setOrigin({r, r});
        hoshi.setPosition({
            X + PADDING + 4 * step,
            Y + PADDING + 4 * step
        });
        hoshi.setFillColor(sf::Color::Black);
        window.draw(hoshi);
    }
    else if (n == 13) {
        for (int i = 3; i <= 9; i += 6) {
            for (int j = 3; j <= 9; j += 6) {
                sf::CircleShape hoshi(r);
                hoshi.setOrigin({r, r});
                hoshi.setPosition({
                    X + PADDING + j * step,
                    Y + PADDING + i * step
                });
                hoshi.setFillColor(sf::Color::Black);
                window.draw(hoshi);
            }
        }
        sf::CircleShape hoshi(r);
        hoshi.setOrigin({r, r});
        hoshi.setPosition({
            X + PADDING + 6 * step,
            Y + PADDING + 6 * step
        });
        hoshi.setFillColor(sf::Color::Black);
        window.draw(hoshi);
    }
    else if (n == 19) {
        for (int i = 3; i <= 15; i += 6) {
            for (int j = 3; j <= 15; j += 6) {
                sf::CircleShape hoshi(r);
                hoshi.setOrigin({r, r});
                hoshi.setPosition({
                    X + PADDING + j * step,
                    Y + PADDING + i * step
                });
                hoshi.setFillColor(sf::Color::Black);
                window.draw(hoshi);
            }
        }
    }

    // Stones
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Piece type = game.getBoard().at(i,j);

            if (type == Piece::Empty) continue;
            if (type != Piece::Black && type != Piece::White) continue;

            sf::CircleShape stone(radius, 64);
            stone.setOrigin({radius, radius});

            stone.setPosition({
                X + PADDING + (j) * step,
                Y + PADDING + (i) * step
            });

            stone.setTexture(type == Piece::Black
                ? &blackStoneTexture
                : &whiteStoneTexture);

            window.draw(stone);
            if (game.isDead(i, j)) {
                const sf::Vector2f center = stone.getPosition();
                for (float angle : {45.f, -45.f}) {
                    sf::RectangleShape cross({radius * 1.4f, 3.f});
                    cross.setOrigin({radius * 0.7f, 1.5f});
                    cross.setPosition(center);
                    cross.setRotation(sf::degrees(angle));
                    cross.setFillColor(sf::Color(220, 45, 45));
                    window.draw(cross);
                }
            }
        }
    }
    // Mark the last move
    const Cell lastMove = game.getBoard().getLastMove();
    if (lastMove.row >= 0 && lastMove.row < n &&
        lastMove.col >= 0 && lastMove.col < n) {
        const Piece piece =
            game.getBoard().at(lastMove.row, lastMove.col);

        if (piece == Piece::Black || piece == Piece::White) {
            const float markerRadius = radius * 0.1f;
            sf::CircleShape marker(markerRadius);
            marker.setOrigin({markerRadius, markerRadius});
            marker.setPosition({
                X + PADDING + lastMove.col * step,
                Y + PADDING + lastMove.row * step
            });
            marker.setFillColor(piece == Piece::Black
                ? sf::Color::White
                : sf::Color::Black);
            marker.setOutlineColor(piece == Piece::Black
                ? sf::Color::White
                : sf::Color::Black);
            marker.setOutlineThickness(2.f);
            window.draw(marker);
        }
    }

    //Score
    // drawScore(window);
}

void BoardUI::drawHoverStone(sf::RenderWindow& window) const {
    const Board& board = game.getBoard();
    const int n = board.getSize();

    if (n < 2 || !window.hasFocus() || board.isGameOver() != -1)
        return;

    const bool isBlack = board.getTurn() == Turn::Black;
    const PlayerConfig& player =
        isBlack ? game.blackPlayer : game.whitePlayer;
    if (player.type != PlayerType::Human) return;

    const sf::Vector2i pixel = sf::Mouse::getPosition(window);
    const auto size = window.getSize();
    if (pixel.x < 0 || pixel.y < 0 ||
        pixel.x >= static_cast<int>(size.x) ||
        pixel.y >= static_cast<int>(size.y))
        return;

    const auto mouse = window.mapPixelToCoords(pixel);
    const float step = (BOARD_SIZE - 2 * PADDING) / (n - 1);
    const float radius = std::min(step * 0.42f, PADDING - 2.f);

    const int c = std::lround((mouse.x - X - PADDING) / step);
    const int r = std::lround((mouse.y - Y - PADDING) / step);
    if (r < 0 || r >= n || c < 0 || c >= n) return;

    const sf::Vector2f center{
        X + PADDING + c * step,
        Y + PADDING + r * step
    };
    const auto delta = mouse - center;
    if (delta.x * delta.x + delta.y * delta.y > radius * radius)
        return;

    if (board.checkMove(r, c) != MoveResult::Success) return;

    sf::CircleShape stone(radius, 64);
    stone.setOrigin({radius, radius});
    stone.setPosition(center);
    stone.setTexture(isBlack
        ? &blackStoneTexture
        : &whiteStoneTexture);
    stone.setFillColor(sf::Color(255, 255, 255, 128));

    window.draw(stone);
}

MoveResult BoardUI::handleClick(const sf::RenderWindow& window, sf::Vector2i pixel) {
    int n = game.getBoard().getSize();
    if (n < 2) return MoveResult::OutOfBounds;

    // Convert mouse position to world coordinates
    sf::Vector2f mouse = window.mapPixelToCoords(pixel);

    float step = (BOARD_SIZE - 2 * PADDING) / (n - 1);
    float radius = std::min(step * 0.42f, PADDING - 2.f);

    // Find nearest intersection
    int c = std::lround((mouse.x - X - PADDING) / step);
    int r = std::lround((mouse.y - Y - PADDING) / step);

    // Check board boundaries
    if (r < 0 || r >= n || c < 0 || c >= n)
        return MoveResult::OutOfBounds;

    // Calculate intersection center
    float centerX = X + PADDING + c * step;
    float centerY = Y + PADDING + r * step;

    float dx = mouse.x - centerX;
    float dy = mouse.y - centerY;

    // Check whether click is inside the circle
    if (dx * dx + dy * dy > radius * radius)
        return MoveResult::OutOfBounds;

    if (game.isMarkingDead()) {
        if (game.getBoard().at(r, c) == Piece::Empty)
            return MoveResult::Occupied;
        game.toggleDead(r, c);
        return MoveResult::Success;
    }

    // Execute move
    return game.play(r, c);
}
