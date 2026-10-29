
#pragma once

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include "board.h"

struct BoardUI {
    // Fixed board dimensions
    static constexpr float BOARD_SIZE = 560.f;
    static constexpr float PADDING = 35.f;
    static constexpr float LINE_WIDTH = 2.f;

    static constexpr float X = 100.f;
    static constexpr float Y = 60.f;

    Board& board;

    BoardUI(Board& b) : board(b) {}

    void draw(sf::RenderWindow& window) const {
        int n = board.getSize();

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
        background.setFillColor(sf::Color(222, 184, 135));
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

        // Stones
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                Piece type = board.at(i,j);

                if (type == Piece::Empty) continue;
                if (type != Piece::Black && type != Piece::White) continue;

                sf::CircleShape stone(radius);
                stone.setOrigin({radius, radius});

                stone.setPosition({
                    X + PADDING + (j) * step,
                    Y + PADDING + (i) * step
                });

                if (type == Piece::White) {
                    stone.setFillColor(sf::Color::White);
                    stone.setOutlineColor(sf::Color::Black);
                    stone.setOutlineThickness(1.f);
                } else {
                    stone.setFillColor(sf::Color::Black);
                }

                window.draw(stone);
            }
        }
    }
    
    bool handleClick(const sf::RenderWindow& window, sf::Vector2i pixel) {
        int n = board.getSize();
        if (n < 2) return false;

        // Convert mouse position to world coordinates
        sf::Vector2f mouse = window.mapPixelToCoords(pixel);

        float step = (BOARD_SIZE - 2 * PADDING) / (n - 1);
        float radius = std::min(step * 0.42f, PADDING - 2.f);

        // Find nearest intersection
        int c = std::lround((mouse.x - X - PADDING) / step);
        int r = std::lround((mouse.y - Y - PADDING) / step);

        // Check board boundaries
        if (r < 0 || r >= n || c < 0 || c >= n)
            return false;

        // Calculate intersection center
        float centerX = X + PADDING + c * step;
        float centerY = Y + PADDING + r * step;

        float dx = mouse.x - centerX;
        float dy = mouse.y - centerY;

        // Check whether click is inside the circle
        if (dx * dx + dy * dy > radius * radius)
            return false;

        // Execute move
        return board.makeMove(r, c);
    }
};
