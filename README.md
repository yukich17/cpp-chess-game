# Checkers Game (C++ / SFML)

## Technologies
- C++17
- SFML 2.5.1 (`Graphics`, `Window`, `System`)
- STL (`std::vector`, `std::pair`)
- Code::Blocks (`shahi.cbp`) & `g++`

This project is a 2D Checkers game implemented in C++ with SFML, featuring single-player mode against a bot, two-player local mode, mandatory captures, multi-jump chains, king promotion, and visual move highlighting.

## Project Structure
- `checker.h` — Core data structures (`Checker` state and sprite, `Move` coordinates and captured pieces).
- `board.h / board.cpp` — Board state, move generation, mandatory capture enforcement, multi-jump handling, king promotion, bot decision logic, and SFML rendering.
- `main.cpp` — Game loop, mode switching, mouse input handling, bot turn timing (`sf::Clock`), and dynamic window status titles.
- `assets/` — Sprite textures for the 8x8 board, regular pieces, and kings.
- `shahi.cbp` — Code::Blocks project configuration linked against SFML 2.5.1.

## Getting Started

### 1) Prerequisites
- `g++` compiler and SFML 2.5.1 installed (or Code::Blocks configured with SFML 2.5.1)
- `assets/` folder placed next to the executable so textures load properly

### 2) Build the project

#### Option A: Using Code::Blocks
- Open `shahi.cbp` and build the `Debug` or `Release` target.

#### Option B: Manual compilation via g++ (example with SFML path)
```bash
g++ -std=c++17 -Wall main.cpp board.cpp -IC:/SFML-2.5.1/include -LC:/SFML-2.5.1/lib -lsfml-graphics -lsfml-window -lsfml-system -o checkers.exe