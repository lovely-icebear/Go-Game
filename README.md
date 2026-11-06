# Go Game

A CS160 course project by **Tuan-Anh Bui** and **Dai-Hao Tran**.

A desktop Go game built with **C++** and **SFML**, featuring local two-player gameplay on a 9×9 board.

## Features

- Home screen, game mode selection, and gameplay screen.
- Local two-player mode with alternating black and white turns.
- Stone group detection and liberty counting.
- Capture of opposing groups with no remaining liberties.
- Suicide move prevention and a simple Ko rule.
- Capture count display for each player.
- Undo and redo support.

## Technologies

- C++17
- SFML 3 for graphics, window management, and input handling
- DejaVu Sans font

## Requirements

- A compiler supporting C++17.
- SFML 3 development libraries.
- `pkg-config` for the build command below.

The current development environment uses SFML 3.0.2.

## Build and Run

From the project root directory on Linux:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o game \
  $(pkg-config --cflags --libs sfml-graphics sfml-window sfml-system)
```

Run the application:

```bash
./game
```

Run the application from the project root so it can load
`assets/fonts/DejaVuSans.ttf`.

## How to Play

1. Select **GAME MODE** → **2 PLAYERS**.
2. Player A plays black and moves first. Player B plays white.
3. Left-click an empty intersection to place a stone.
4. Capture opposing groups by removing all their liberties.
5. Use **Undo** to reverse a move or **Redo** to restore it.
6. Select **BACK** to return to the mode selection screen.

Selecting **2 PLAYERS** again starts a new game.

## Project Structure

```text
Go-Game/
├── assets/
│   ├── fonts/       # Fonts used by the interface
│   ├── sounds/      # Reserved for sound assets
│   └── stones/      # Reserved for stone images
├── include/         # Header files
├── src/             # C++ source files
├── docs/            # Project documentation directory
├── videos/          # Demo video directory
└── README.md
```

### Main Components

- **Board**: Manages board state, turns, stone groups, liberties, captures,
  and move validation.
- **Game**: Handles moves and maintains undo/redo history.
- **BoardUI**: Renders the board, stones, and capture counts, and handles
  board clicks.
- **HomePage, ModeSelectPage, GamePage**: Implement the application screens.
- **main.cpp**: Initializes the application and coordinates screen navigation.

## Current Limitations

- The interface currently offers only a 9×9 board and local two-player mode.
- Displayed scores count captured stones; they do not represent final Go scores.
- Passing, resignation, and automatic game ending are not implemented.
- Territory scoring, komi, and winner determination are not implemented.
- AI opponents, online multiplayer, and game saving/loading are not available.

## Future Improvements

- Implement passing, game ending, and final scoring.
- Add selectable board sizes.
- Display the current player's turn.
- Support saving and loading games.
- Improve the interface and add sound effects.

## Authors

- Tuan-Anh Bui
- Dai-Hao Tran