# Dungeon Game

A grid-based dungeon crawler game built with C++ and SFML, featuring intelligent enemy AI, save/load functionality, and strategic gameplay mechanics.

## Overview

Dungeon Game is a turn-based strategy game where players navigate through a procedurally generated dungeon, collect items, avoid or fight enemies, and reach the exit while managing their health. The game features A* pathfinding for enemy AI, allowing enemies to intelligently pursue the player.

## Features

- **Grid-Based Dungeon System**: Navigate through a 10x16 tile dungeon with walls, open spaces, and strategic layouts
- **Intelligent Enemy AI**: Enemies use A* pathfinding algorithm to find optimal paths toward the player
- **Health Management**: Players lose health when moving or encountering enemies, and can restore health by collecting items
- **Save/Load System**: Save your progress and resume later with a simple text-based save system
- **Dynamic Programming Suggestions**: Press 'R' to get the optimal remaining health calculation for reaching the exit
- **SFML Graphics**: Modern, colorful tile-based rendering with real-time HUD display
- **Strategic Gameplay**: Balance risk and reward as you plan your route through the dungeon

## Requirements

### Dependencies

- **C++ Compiler**: GCC or Clang with C++17 support
- **SFML Library**: Version 2.5 or higher
  - `libsfml-graphics`
  - `libsfml-window`
  - `libsfml-system`

### System Requirements

- Linux, Windows, or macOS
- Font support (optional, for HUD text display)

## Installation

### Installing SFML

#### Ubuntu/Debian
```bash
sudo apt-get install libsfml-dev
```

#### macOS (Homebrew)
```bash
brew install sfml
```

#### Windows
Download SFML from [www.sfml-dev.org](https://www.sfml-dev.org/download.php) and follow the installation instructions.

### Building the Project

1. Clone or download this repository
2. Navigate to the project directory
3. Build using the provided Makefile:

```bash
make
```

This will create an executable named `dungeon_sfml`.

### Cleaning Build Artifacts

```bash
make clean
```

## How to Play

### Controls

- **W** - Move up
- **S** - Move down
- **A** - Move left
- **D** - Move right
- **R** - Calculate and display optimal remaining health suggestion
- **K** - Save game to `save.txt`
- **L** - Load game from `save.txt`
- **Q** - Quit game

### Game Mechanics

- **Health System**: 
  - You lose 1 health point for each move
  - Collecting items restores 3 health (max 20)
  - Encountering an enemy costs 4 health
  - If health reaches 0, you die and the game ends

- **Enemy Behavior**:
  - Enemies use A* pathfinding to chase the player
  - Enemy paths are recalculated every 20 game ticks
  - Enemies move every 10 game ticks
  - If an enemy reaches your position, you take 4 damage

- **Victory Condition**:
  - Reach the exit cell (marked in yellow) to win

- **Game Elements**:
  - **Walls** (Gray): Block movement
  - **Player** (Green): Your character
  - **Exit** (Yellow): Goal destination
  - **Items** (Blue): Health restoration items
  - **Enemies** (Red): Hostile monsters that pursue you

## Project Structure

```
Dungeon Game/
├── src/
│   └── main.cpp          # Main game logic and SFML rendering
├── Makefile              # Build configuration
└── README.md            # This file
```

## Technical Details

### Algorithms

- **A* Pathfinding**: Implemented for enemy AI to find optimal paths to the player
- **Dynamic Programming**: Used to calculate the best possible remaining health when reaching the exit

### Architecture

- Grid-based game state management
- Event-driven input handling via SFML
- Tick-based enemy movement system
- Simple text-based serialization for save/load

## Author

**WolfHakeem**

## License

This project is provided as-is for educational and entertainment purposes.

## Future Enhancements

Potential improvements for future versions:
- Multiple dungeon layouts/levels
- Different enemy types with varying behaviors
- Power-ups and special items
- Sound effects and music
- Configurable difficulty levels
- High score system

---

Enjoy exploring the dungeon and good luck reaching the exit!