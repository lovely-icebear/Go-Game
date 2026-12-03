#include "ModeSelectPage.h"

void setTwoPlayersMode(Game & game) {
    game.blackPlayer.type = PlayerType::Human;
    game.blackPlayer.difficulty = AIDifficulty::Easy;
    game.whitePlayer.type = PlayerType::Human;
    game.whitePlayer.difficulty = AIDifficulty::Easy;
}

void setEasyAIMode(Game & game) {
    game.blackPlayer.type = PlayerType::Human;
    game.blackPlayer.difficulty = AIDifficulty::Easy;
    game.whitePlayer.type = PlayerType::AI;
    game.whitePlayer.difficulty = AIDifficulty::Easy;
}

void setMediumAIMode(Game & game) {
    setEasyAIMode(game);
    game.whitePlayer.difficulty = AIDifficulty::Medium;
}

void setHardAIMode(Game & game) {
    setEasyAIMode(game);
    game.whitePlayer.difficulty = AIDifficulty::Hard;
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

    drawButton(
        window,
        font,
        modeSelectButton.getBoardSizeButton(),
        "Board Size: " + sBoardSize[modeSelectButton.boardSizeID] + "x" + sBoardSize[modeSelectButton.boardSizeID],
        false, modeSelectButton.boardSizeState
    );
}
