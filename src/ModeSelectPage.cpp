#include "ModeSelectPage.h"

void setTwoPlayersMode(Game & game) {
    game.blackPlayer.type = PlayerType::Human;
    game.blackPlayer.difficulty = AIDifficulty::Easy;
    game.whitePlayer.type = PlayerType::Human;
    game.whitePlayer.difficulty = AIDifficulty::Easy;
}

static void setAIMode(Game& game, Turn humanColor, AIDifficulty difficulty) {
    game.blackPlayer = {
        humanColor == Turn::Black ? PlayerType::Human : PlayerType::AI,
        AIDifficulty::Easy
    };
    game.whitePlayer = {
        humanColor == Turn::White ? PlayerType::Human : PlayerType::AI,
        AIDifficulty::Easy
    };
    auto& aiPlayer = humanColor == Turn::Black ? game.whitePlayer : game.blackPlayer;
    aiPlayer.difficulty = difficulty;
}

void setEasyAIMode(Game & game, Turn humanColor) {
    setAIMode(game, humanColor, AIDifficulty::Easy);
}

void setMediumAIMode(Game & game, Turn humanColor) {
    setAIMode(game, humanColor, AIDifficulty::Medium);
}

void setHardAIMode(Game & game, Turn humanColor) {
    setAIMode(game, humanColor, AIDifficulty::Hard);
}

void drawModeSelect(
    sf::RenderWindow& window,
    const sf::Font& font,
    const ModeSelectButton& modeSelectButton
) {
    drawText(
        window, font, "SELECT GAME MODE",
        50, {640.f, 180.f}
    );

    if (gameMode == GameMode::AImode) {
        drawButton(
            window, font,
            modeSelectButton.getHumanColorButton(),
            modeSelectButton.humanColor == Turn::Black ? "Human: Black" : "Human: White",
            false, modeSelectButton.humanColorState
        );

        drawButton(
            window, font,
            modeSelectButton.getEasyAIModeButton(),
            "EASY", false, modeSelectButton.easyAIState
        );

        drawButton(
            window, font,
            modeSelectButton.getMediumAIModeButton(),
            "MEDIUM", false, modeSelectButton.mediumAIState
        );

        drawButton(
            window, font,
            modeSelectButton.getHardAIModeButton(),
            "HARD", false, modeSelectButton.hardAIState
        );
    }
    else {
        drawButton(
            window, font,
            modeSelectButton.getTwoPlayersModeButton(),
            "PvP", false, modeSelectButton.twoPlayersState
        );

        drawButton(
            window, font,
            modeSelectButton.getAIModeButton(),
            "PvAI", false, modeSelectButton.aiState
        );

        drawButton(
            window, font,
            modeSelectButton.getLoadGameButton(),
            "Load Game", false, modeSelectButton.loadGameState
        );
    }

    drawBackButton(window, modeSelectButton.getBackButton(), modeSelectButton.backState);

    if (gameMode != GameMode::AImode) {
        drawButton(
            window,
            font,
            modeSelectButton.getBoardSizeButton(),
            "Board Size: " + sBoardSize[modeSelectButton.boardSizeID] + "x" + sBoardSize[modeSelectButton.boardSizeID],
            false, modeSelectButton.boardSizeState
        );
    }
}
