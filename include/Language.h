#pragma once

#include <SFML/System/String.hpp>
#include <string>

enum class Language {
    English,
    Chinese,
    Vietnamese
};

extern Language currentLanguage;

enum class TextId {
    None,
    GameTitle,
    GameMode,
    SelectGameMode,
    HumanBlack,
    HumanWhite,
    Easy,
    Medium,
    Hard,
    PvP,
    PvAI,
    LoadGame,
    BoardSize,
    Settings,
    Rules,
    Finish,
    AI,
    Human,
    PlayerA,
    PlayerB,
    Pieces,
    Territory,
    Komi,
    Score,
    SelectDeadGroups,
    UnmarkDeadGroups,
    ConfirmDeadGroups,
    Occupied,
    Ko,
    OutOfBounds,
    Success,
    Suicide,
    BlackCapturesOne,
    BlackCapturesMany,
    WhiteCapturesOne,
    WhiteCapturesMany,
    GameOver,
    WinnerBlack,
    WinnerWhite,
    LoserBlack,
    LoserWhite,
    PlayAgain,
    Home,
    ResetTitle,
    ResetMessage,
    ResignTitle,
    ResignMessage,
    Confirm,
    Cancel,
    SaveGame,
    LoadGameTitle,
    SlotLabel,
    SlotUnavailable,
    SlotEmpty,
    Close,
    LoadFailed,
    SaveFailed,
    SavedToSlot,
    RulesReadFailed,
    RulesEmpty,
    RulesOpenFailed,
    LanguageLabel,
    BackgroundVolumeLabel,
    SoundEffectsLabel,
    Count
};

std::string tr(TextId id, const std::string& number = "");
sf::String utf8(const std::string& value);
const char* ruleFilePath();
