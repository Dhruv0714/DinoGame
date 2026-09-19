# Dino Runner

A simple Dino Runner game built in C++ using SFML 3 and CMake.

## Project Structure

```text
Dino/
├── assets/
│   └── dino.png
├── include/
│   ├── CollisionDetector.h
│   ├── Dinosaur.h
│   ├── Game.h
│   ├── Ground.h
│   ├── InputHandler.h
│   ├── Obstacle.h
│   └── ScoreManager.h
├── src/
│   ├── CollisionDetector.cpp
│   ├── Dinosaur.cpp
│   ├── Game.cpp
│   ├── Ground.cpp
│   ├── InputHandler.cpp
│   ├── Obstacle.cpp
│   └── ScoreManager.cpp
├── CMakeLists.txt
├── main.cpp
└── README.md
```

## Requirements

- C++ compiler with C++17 support
- CMake
- Ninja
- SFML 3 (configured through CMake)

## Build and Run

From the project root:

```bash
cd ~/Documents/Dino
```

Configure CMake:

```bash
cmake -S . -B build -G Ninja -DCMAKE_POLICY_VERSION_MINIMUM=3.5
```

Build:

```bash
cmake --build build
```

Run:

```bash
./build/DinoRunner
```

> Run the executable from the project root so that `assets/dino.png` is found correctly.

## Controls

| Key | Action |
|---|---|
| `Space` | Jump |
| `R` | Restart after Game Over |

## Gameplay

- The dinosaur jumps over incoming obstacles.
- Gravity brings the dinosaur back to the ground.
- Collision with an obstacle causes Game Over.
- Game speed gradually increases.
- The score and best score are displayed.
- Press `R` to restart after Game Over.

## Dino Sprite and Hitbox

The Dino image is stored at:

```text
assets/dino.png
```

The visual dinosaur uses an `sf::Sprite`, while collision detection uses a separate `sf::RectangleShape`.

This allows the visual sprite to be resized or repositioned without changing the collision hitbox.

## Rebuilding After Code Changes

After modifying C++ source files:

```bash
cmake --build build
./build/DinoRunner
```

You normally do not need to run the CMake configuration command again.

## Clean Rebuild

If you need to recreate the build directory:

```bash
rm -rf build
cmake -S . -B build -G Ninja -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build
./build/DinoRunner
```

## Troubleshooting

### `build.ninja: No such file or directory`

Configure the project first:

```bash
cmake -S . -B build -G Ninja -DCMAKE_POLICY_VERSION_MINIMUM=3.5
```

Then:

```bash
cmake --build build
```

### Generator mismatch

If CMake says Ninja does not match the previously used Unix Makefiles generator:

```bash
rm -rf build
cmake -S . -B build -G Ninja -DCMAKE_POLICY_VERSION_MINIMUM=3.5
```

### `Failed to load image`

Make sure the image exists here:

```text
assets/dino.png
```

Check with:

```bash
ls -lh assets/dino.png
```

Run the game from the project root:

```bash
./build/DinoRunner
```

## Main Components

- `Game` — main game loop, input, updates, rendering, obstacle spawning, and restart
- `Dinosaur` — jumping, gravity, sprite, and collision hitbox
- `Obstacle` — obstacle behavior and rendering
- `CollisionDetector` — collision detection
- `Ground` — ground handling
- `InputHandler` — keyboard input
- `ScoreManager` — score and Game Over display

## License

This project is for educational/project use.
