# Go Game

A CS160 course project by **Tuan-Anh Bui** and **Dai-Hao Tran**.

A desktop Go game built with **C++** and **SFML**, featuring local two-player gameplay on a 9×9 board.

## Features

- Board sizes 9×9, 13×13 and 19×19.
- Two-player mode and Player vs AI (Easy / Medium / Hard); in AI mode you can
  choose to play Black or White.
- Captures, suicide prevention and a simple Ko rule.
- Pass, resign, and end of game after two consecutive passes, followed by
  marking dead stones and area scoring (stones + territory, komi 7.5).
- Undo / redo (in AI mode one undo takes back your move and the AI's reply).
- Three save slots; save/load includes the player setup, the full move
  history (passes and resignation too) and the undo/redo position.
- The AI thinks on a background thread, so the window stays responsive.
- Sound effects and background music.
- In-game rules dialog.

## Technologies

- C++17
- SFML 3 (graphics, window, system, audio)
- DejaVu Sans font

## Requirements

- A compiler supporting C++17.
- SFML 3 development libraries, including the audio module.
- `pkg-config` for the build command below.

The current development environment uses SFML 3.0.2.

## Build and Run

From the project root directory on Linux:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o game \
  $(pkg-config --cflags --libs sfml-graphics sfml-window sfml-system sfml-audio)
```

Without `pkg-config`:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o game \
  -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

Run the application from the project root so it can find the `assets/` folder:

```bash
./game
```

## How to Play

1. Select **GAME MODE**, choose the board size, then **2 PLAYERS** or
   **AI** (pick your colour and the difficulty).
2. Black moves first. Left-click an empty intersection to place a stone.
3. Capture opposing groups by removing all their liberties.
4. **Pass** twice in a row to end the game, click dead groups to mark them,
   then press **FINISH** to see the result.
5. **Undo/Redo** move through the history, **Resign** gives up the game,
   **Save** stores the game in one of three slots (**LOAD GAME** on the mode
   screen restores it).

## Project Structure

```text
Go-Game/
├── assets/
│   ├── backgrounds/ # Background images
│   ├── boards/      # Board texture
│   ├── fonts/       # Fonts used by the interface
│   ├── sounds/      # Sound effects and music
│   ├── stones/      # Stone images
│   └── ui/          # Button and panel images
├── include/         # Header files
├── src/             # C++ source files
├── saves/           # Save slots (created at runtime, not tracked by git)
├── docs/            # Project documentation
├── videos/          # Demo videos
└── README.md
```

### Main Components

- **Board**: board state, turns, groups, liberties, captures, move validation
  and scoring.
- **Game**: move history, undo/redo, pass/resign, dead-stone marking,
  save/load, and the bridge to the AI.
- **AI**: Easy (random legal move), Medium (minimax depth 2) and Hard
  (alpha-beta search).
- **BoardUI**: renders the board and stones and handles board clicks.
- **HomePage, ModeSelectPage, GamePage**: draw each screen and handle its
  button clicks.
- **SaveSlotDialog, ConfirmDialog, RuleDialog**: pop-up dialogs.
- **main.cpp**: window setup, main loop, AI worker thread and sounds.

## Current Limitations

- Only simple Ko is checked (no superko).
- When a game that ended by two passes is loaded, dead stones must be marked
  again (the marking itself is not stored in the save file).
- No online multiplayer.

## Authors

- Tuan-Anh Bui
- Dai-Hao Tran