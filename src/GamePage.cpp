#include "GamePage.h"
#include <iostream>
#include <array>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include "ModeSelectPage.h"

namespace {

constexpr float playerPanelHeight = 134.f;

sf::Texture loadActionButtonTexture(const char* path) {
    sf::Texture texture;
    if (!texture.loadFromFile(path)) {
        throw std::runtime_error(std::string("Cannot load game button texture: ") + path);
    }
    texture.setSmooth(true);
    return texture;
}

std::string formatScore(double value) {
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::fixed << std::setprecision(1) << value;
    return stream.str();
}

sf::Texture loadPanelTexture() {
    sf::Texture texture;
    // Use only the wooden frame, excluding the preview's transparent margins.
    if (!texture.loadFromFile("assets/ui/player-score-panel.png", false,
            sf::IntRect{{128, 188}, {1416, 554}})) {
        throw std::runtime_error("Cannot load player score panel");
    }
    texture.setSmooth(true);
    return texture;
}

sf::Texture loadPlayerStone(bool black) {
    sf::Texture texture;
    const auto crop = black
        ? sf::IntRect{{120, 123}, {1005, 1017}}
        : sf::IntRect{{128, 140}, {982, 1000}};
    if (!texture.loadFromFile(black
            ? "assets/stones/black.png" : "assets/stones/white.png",
            false, crop)) {
        throw std::runtime_error("Cannot load player panel stone");
    }
    texture.setSmooth(true);
    return texture;
}

void drawPanelText(sf::RenderWindow& window, const sf::Font& font,
                   const std::string& value, unsigned int size,
                   sf::Vector2f position, sf::Color color,
                   float maxWidth, bool centered = false) {
    sf::Text text(font, utf8(value), size);
    text.setFillColor(color);
    const auto bounds = text.getLocalBounds();
    const float scale = bounds.size.x > maxWidth
        ? maxWidth / bounds.size.x : 1.f;
    text.setScale({scale, scale});
    text.setOrigin({bounds.position.x + (centered ? bounds.size.x / 2.f : 0.f),
                    bounds.position.y + bounds.size.y / 2.f});
    text.setPosition(position);
    window.draw(text);
}

void drawFinishButton(sf::RenderWindow& window, const sf::Font& font,
                      const GamePageButton& buttons) {
    static const sf::Texture texture = loadActionButtonTexture("assets/ui/FinishButton.png");
    const auto& bounds = buttons.getFinishButton();
    const auto& state = buttons.finishState;
    drawIconButton(window, bounds, texture, state);

    auto center = bounds.getCenter();
    if (state.pressed && state.hovered) center.y += 2.f;
    else if (state.hovered) center.y -= 2.f;
    drawPanelText(window, font, tr(TextId::Finish), 26, center,
                  sf::Color(255, 239, 203), bounds.size.x - 48.f, true);
}

void drawPlayerPanel(sf::RenderWindow& window, const sf::Font& font,
                     const Game& game, Player player, sf::Vector2f position) {
    static const sf::Texture panelTexture = loadPanelTexture();
    static const sf::Texture blackStone = loadPlayerStone(true);
    static const sf::Texture whiteStone = loadPlayerStone(false);
    constexpr float width = 344.f;
    const sf::Color cream(255, 239, 203);
    const sf::Color brown(65, 31, 10);

    sf::RectangleShape panel({width, playerPanelHeight});
    panel.setPosition(position);
    panel.setTexture(&panelTexture);
    window.draw(panel);

    const bool black = player == Player::A;
    const Board& board = game.getBoard();
    const PlayerConfig& config = black ? game.blackPlayer : game.whitePlayer;
    const Piece piece = black ? Piece::Black : Piece::White;
    const bool active = board.isGameOver() < 0 &&
        board.getTurn() == (black ? Turn::Black : Turn::White);

    // Keep the icon's space reserved even when this player is not active.
    if (active) {
        sf::CircleShape stone(23.f, 64);
        stone.setPosition(position + sf::Vector2f{24.f, 26.f});
        stone.setTexture(black ? &blackStone : &whiteStone);
        window.draw(stone);
    }

    const std::string type = config.type == PlayerType::AI ? tr(TextId::AI) : tr(TextId::Human);
    drawPanelText(window, font, type, 15,
                  position + sf::Vector2f{80.f, 47.f}, cream, 159.f);
    // PlayerConfig currently has no name field; use stable display names.
    drawPanelText(window, font, black ? tr(TextId::PlayerA) : tr(TextId::PlayerB), 20,
                  position + sf::Vector2f{80.f, 27.f}, cream, 159.f);
    // The third information line at y + 67 is intentionally left blank.

    double pieces = board.getPiece(piece);
    // Read the komi contribution from the existing total, avoiding a second
    // hard-coded scoring rule in the UI.
    const double komi = board.getScore(player) - pieces - board.getTerritory(piece);
    const double total = game.previewScore(player);
    if (game.isMarkingDead()) {
        for (int r = 0; r < board.getSize(); ++r)
            for (int c = 0; c < board.getSize(); ++c)
                if (board.at(r, c) == piece && game.isDead(r, c)) --pieces;
    }
    const double territory = total - pieces - komi;
    const std::array<TextId, 3> labels{{TextId::Pieces, TextId::Territory, TextId::Komi}};
    const std::array<double, 3> values{{pieces, territory, komi}};
    const std::array<float, 3> centers{{48.f, 124.f, 198.f}};
    for (std::size_t i = 0; i < values.size(); ++i) {
        drawPanelText(window, font, tr(labels[i]), 12,
                      position + sf::Vector2f{centers[i], 96.f}, cream, 60.f, true);
        drawPanelText(window, font, formatScore(values[i]), 15,
                      position + sf::Vector2f{centers[i], 110.f}, cream, 60.f, true);
    }
    drawPanelText(window, font, tr(TextId::Score), 12,
                  position + sf::Vector2f{282.f, 33.f}, brown, 80.f, true);
    drawPanelText(window, font, formatScore(total), 30,
                  position + sf::Vector2f{282.f, 74.f}, brown, 82.f, true);
}

} // namespace

void drawPlaying(
    sf::RenderWindow& window,
    const BoardUI& ui,
    const sf::Font& font,
    GamePageButton& gamePageButton
) {
    static const sf::Texture passTexture = loadActionButtonTexture("assets/ui/PassButton.png");
    static const sf::Texture resignTexture = loadActionButtonTexture("assets/ui/ResignButton.png");
    static const sf::Texture resetTexture = loadActionButtonTexture("assets/ui/ResetButton.png");
    static const sf::Texture saveTexture = loadActionButtonTexture("assets/ui/SaveButton.png");

    ui.draw(window);

    const sf::Vector2f firstPanelPosition{700.f, 75.f};
    constexpr float panelGap = 20.f;
    drawPlayerPanel(window, font, ui.game, Player::A, firstPanelPosition);
    drawPlayerPanel(window, font, ui.game, Player::B,
                    firstPanelPosition + sf::Vector2f{0.f, playerPanelHeight + panelGap});

    drawBackButton(window, gamePageButton.getBackButton(), gamePageButton.backState);
    drawIconButton(window, gamePageButton.getPassButton(), passTexture,
                   gamePageButton.passState);
    if (ui.game.isMarkingDead()) {
        drawText(window, font, tr(TextId::SelectDeadGroups), 24, {872.f, 440.f}, 344.f);
        drawText(window, font, tr(TextId::UnmarkDeadGroups), 20, {872.f, 475.f}, 344.f);
        drawText(window, font, tr(TextId::ConfirmDeadGroups), 20, {872.f, 510.f}, 344.f);
        drawFinishButton(window, font, gamePageButton);
    }
    drawUndoButton(window, gamePageButton.getUndoButton(), ui.game.canUndo(), gamePageButton.undoState);
    drawRedoButton(window, gamePageButton.getRedoButton(), ui.game.canRedo(), gamePageButton.redoState);
    drawIconButton(window, gamePageButton.getResignButton(), resignTexture, gamePageButton.resignState);
    drawIconButton(window, gamePageButton.getResetButton(), resetTexture, gamePageButton.resetState);
    drawIconButton(window, gamePageButton.getSaveGameButton(), saveTexture, gamePageButton.saveGameState);

    if (ui.game.noticeRemainTime > 0) {
        drawText (
            window, font,
            gamePageButton.getLastMoveStateName(ui),
            24,
            gamePageButton.getLastMoveStateNamePosition(), 344.f
        );
        ui.game.noticeRemainTime--;
    }

    if (ui.game.captureNotification.getNotice().first != -1) {
        auto noticeType = ui.game.captureNotification.getNotice();
        const TextId noticeId = noticeType.first == 1
            ? (noticeType.second == 1 ? TextId::BlackCapturesOne : TextId::BlackCapturesMany)
            : (noticeType.second == 1 ? TextId::WhiteCapturesOne : TextId::WhiteCapturesMany);
        const std::string notice = tr(noticeId, std::to_string(noticeType.second));
        drawText(
            window, font,
            notice,
            24,
            {gamePageButton.getCaptureNotificationPosition().x, gamePageButton.getCaptureNotificationPosition().y},
            344.f
        );
        ui.game.captureNotification.updateRemainTime();
    }

    if (!ui.game.isMarkingDead()) {
        drawGameResultPanel(window, font, ui.game.getBoard(), gamePageButton);
    }
}

void drawGameResultPanel(
    sf::RenderWindow& window,
    const sf::Font& font,
    const Board& board,
    const GamePageButton& gamePageButton
) {
    const int result = board.isGameOver();
    if (result != 0 && result != 1) return;

    const sf::Vector2f center = window.getView().getCenter();
    const sf::Vector2f viewSize = window.getView().getSize();

    sf::RectangleShape overlay(viewSize);
    overlay.setPosition(center - viewSize / 2.f);
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    window.draw(overlay);

    // Loaded once (static) instead of reading the PNG from disk every frame.
    static const sf::Texture panelTexture =
        loadActionButtonTexture("assets/ui/information-panel.png");

    sf::Sprite panel(panelTexture);

    // Đặt kích thước panel là 600x300
    sf::Vector2u textureSize = panelTexture.getSize();
    panel.setScale(
        sf::Vector2f{800.f / textureSize.x, 400.f / textureSize.y}
    );

    panel.setPosition(center - sf::Vector2f{400.f, 200.f});
    window.draw(panel);

    drawText(window, font, tr(TextId::GameOver),
             30, center + sf::Vector2f{0.f, -100.f});
    drawText(window, font,
             result == 0 ? tr(TextId::WinnerBlack) : tr(TextId::WinnerWhite),
             24, center + sf::Vector2f{0.f, -45.f});
    drawText(window, font,
             result == 0 ? tr(TextId::LoserWhite) : tr(TextId::LoserBlack),
             24, center);

    drawButton(window, font, gamePageButton.getPlayAgainButton(center), tr(TextId::PlayAgain),
               false, gamePageButton.playAgainState);
    drawButton(window, font, gamePageButton.getResultModeButton(center), tr(TextId::GameMode),
               false, gamePageButton.resultModeState);
    drawButton(window, font, gamePageButton.getResultHomeButton(center), tr(TextId::Home),
               false, gamePageButton.resultHomeState);
}

void handleGamePageRelease(
    GamePageButton& gamePageButton,
    Game& game,
    Screen& screen,
    SaveSlotDialog& saveSlotDialog,
    ConfirmDialog& confirmDialog,
    ConfirmKind& pendingConfirmation
) {
    // Result panel (game over and dead stones already confirmed)
    if (game.getBoard().isGameOver() >= 0 && !game.isMarkingDead()) {
        if (gamePageButton.playAgainState.clicked) {
            game.reset();
        }
        else if (gamePageButton.resultModeState.clicked) {
            screen = Screen::ModeSelect;
            gameMode = GameMode::Null;
        }
        else if (gamePageButton.resultHomeState.clicked) {
            screen = Screen::Home;
        }
        return;
    }

    if (gamePageButton.backState.clicked) {
        screen = Screen::ModeSelect;
        gameMode = GameMode::Null;
    }
    else if (gamePageButton.saveGameState.clicked) {
        saveSlotDialog.open(SaveSlotMode::Save);
    }
    else if (gamePageButton.finishState.clicked) {
        game.confirmDead();
    }
    else if (gamePageButton.passState.clicked) {
        game.pass();
    }
    else if (gamePageButton.undoState.clicked) {
        game.undo();
    }
    else if (gamePageButton.redoState.clicked) {
        game.redo();
    }
    else if (gamePageButton.resignState.clicked) {
        pendingConfirmation = ConfirmKind::Resign;
        confirmDialog.open(pendingConfirmation);
    }
    else if (gamePageButton.resetState.clicked) {
        pendingConfirmation = ConfirmKind::Reset;
        confirmDialog.open(pendingConfirmation);
    }
}
