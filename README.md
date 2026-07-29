# Pong

Two-player Pong built with SFML 3.

## Building

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Requires SFML 3:

```
brew install sfml
```

## Controls

| Player | Movement    |
|--------|-------------|
| Left   | W / S       |
| Right  | Up / Down   |

| Action | Key         |
|--------|-------------|
| Start  | Enter       |
| Reset  | R           |
| Quit   | Q           |

## Game states

START -> title screen, Enter begins the game. RUNNING -> active play.
When the ball exits left or right the score increments and the game enters
WAITING_FOR_RESET, showing the score and waiting for R to reset positions
and return to RUNNING. Q from any state stops the game (STOPPED).

## Implementation

Written in C++23 with no dependencies beyond SFML. The main loop lives in
`src/main.cpp` and calls `pong.step()` until the state is STOPPED.

### Architecture

The `Pong` class owns the window, font, paddles, ball, state, and scores.
Each frame:

1. `handleEvents()` reads input and moves paddles or transitions state
2. During RUNNING, `step()` moves the ball and checks collisions
3. Everything is drawn to the window

### Paddle

`Paddle` is header-only. It holds a `sf::RectangleShape` and its starting
position. Movement is clamped with `std::clamp` so the paddle never leaves
the window. The `Direction` enum (UP/DOWN) uses `std::to_underlying` to
convert to +1/-1. The constructor takes a color, a window reference, and
the initial position.

### Ball

`Ball` uses `sf::Angle` for direction. Each frame calls `move()` with the
current heading. When a collision occurs, `rewind()` undoes the last move
before applying the new angle, preventing double-movement in a single frame.

### Collisions

Collision checks in `step()` happen in order:

1. Left paddle hit -> the bounce angle depends on where the ball hits
   the paddle: `MAX_ANGLE * hitPos`, where hitPos is the relative impact
   position normalized to [-1, 1]. Hitting near the edge produces sharper
   angles.
2. Right paddle hit -> same calculation, but the angle is mirrored
   (180 - theta).
3. Top/bottom walls -> the Y axis is reflected (`-getHeading()`).
4. Ball exits left or right -> score is incremented and the game
   transitions to WAITING_FOR_RESET.

### Configuration

Everything lives in `include/config.hpp`: dimensions, speeds, colors,
key bindings, positions. Namespaces are nested
(`conf::game::paddle::color::LEFT`, `conf::position::paddle::RIGHT`, etc.).
Key names are generated dynamically with `sf::Keyboard::getDescription()`
and baked into UI strings via `std::format`.

### Font

JetBrainsMono Nerd Font is embedded in the binary through `Font.hpp`
and loaded with `font.openFromMemory()`. No external files at runtime.

### Score display

Three separate `sf::Text` objects (left, dash, right) share the same Y
center. The left score is red, right is blue, dash is white. 100pt bold.
Scores are `std::uint_fast16_t`. The reset screen shows the score along
with "Press R to reset" and "Press Q to quit".
