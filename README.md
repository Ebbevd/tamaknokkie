# tamaknokkie

A custom Tamagotchi-style virtual pet written in C++20.

The project is built in layers: the pet's logic is completely separate from
the screen, keyboard, clock and disk. That makes the game easy to test, and it
means the same pet can run in a terminal, in a graphical window, or later on a
small embedded display.

---

## Table of contents

1. [Features](#1-features)
2. [Architecture](#2-architecture)
3. [Project layout](#3-project-layout)
4. [How the pieces fit together](#4-how-the-pieces-fit-together)
5. [Building](#5-building)
6. [Running](#6-running)
7. [Testing](#7-testing)
8. [Roadmap](#8-roadmap)

---

## 1. Features

- A pet with needs that decay over time: hunger, happiness, energy, hygiene
- A state machine for behaviour: idle, eating, sleeping, sick, dead
- Life stages based on age (egg, baby, child, adult)
- Saving and loading, including catch-up for the time the game was closed
- Two frontends: a terminal version and an optional SDL3 window version

---

## 2. Architecture

The code is split into three layers. Each layer only depends on the one
below it.

| Layer      | Folder         | Responsibility                            |
|------------|----------------|-------------------------------------------|
| App        | `src/app/`     | Entry points; wires everything together   |
| Platform   | `src/platform/`| Input, drawing, clock and saving          |
| Core       | `src/core/`    | Pure game logic, no I/O, no real clock    |

The most important rule: **the core never talks to the outside world.** It
does not read the keyboard, print to the screen, access files, or ask the
system for the current time. Everything it needs is handed to it.

---

## 3. Project layout

```text
tamaknokkie/
├── CMakeLists.txt
├── README.md
├── assets/                    sprites and sounds (SDL frontend)
├── src/
│   ├── core/                  pure game logic
│   │   ├── pet.{h,cpp}
│   │   ├── needs.{h,cpp}
│   │   ├── pet_state_machine.{h,cpp}
│   │   ├── action.h
│   │   └── game.{h,cpp}
│   ├── platform/              interfaces and implementations
│   │   ├── renderer.h
│   │   ├── input.h
│   │   ├── clock.{h,cpp}
|   |   ├── command_manager.cpp
│   │   ├── storage.h
│   │   ├── FileStorage
│   │   ├── terminal_input.{h, cpp}
|   |   ├── terminal_renderer.h
│   │   └── sdl/               optional SDL3 versions
|   |     ├── sdl_renderer.{h, cpp}
|   |     └── sdl_input.{h, cpp}
│   └── app/
│       ├── main_cli.cpp
│       └── main_sdl.cpp
└── tests/
```

### What each file does

**Core (`src/core/`)**

| File                    | Purpose                                              |
|-------------------------|------------------------------------------------------|
| `pet`                   | The pet's data: stats, age and life stage            |
| `needs`                 | Hunger, happiness, energy and hygiene, and how fast they decay |
| `pet_state_machine`     | Behaviour states and the rules for moving between them |
| `action.h`              | Enum of player actions: Feed, Play, Clean, Sleep, Heal |
| `game`                  | Ties it together with `update(dt)` and `handle(action)` |

**Platform (`src/platform/`)**

| File                         | Purpose                                         |
|------------------------------|-------------------------------------------------|
| `renderer.h`                 | Interface for drawing the pet and messages      |
| `input.h`                    | Interface for reading player input              |
| `clock.h`                    | Interface for measuring elapsed time            |
| `storage.h`                  | Interface for saving and loading                |
| `command_manager`            | Handles the CLI commands for the pet           |
| `FileStorage`                | Real implementations using the OS and the disk  |
| `terminal_input/terminal_renderer`     | Text-based frontend                             |
| `sdl/`                       | Window, sprites and sound using SDL3 (input & renderer)            |

**App (`src/app/`)**

| File            | Purpose                                              |
|-----------------|------------------------------------------------------|
| `main_cli.cpp`  | Builds the terminal version and runs the game loop   |
| `main_sdl.cpp`  | Builds the SDL3 version and runs the game loop       |

---

## 4. How the pieces fit together

### The game loop

Each frame, `main` does the following:

1. Read input and translate it into an `Action`
2. Call `game.handle(action)`
3. Call `game.update(dt)`, where `dt` is the time since the last frame
4. Pass a read-only snapshot of the pet to the renderer

### Needs

Each need is a number from 0 to 100 that decays at a configurable rate. The
rates live in a data structure, so difficulty can be tuned without changing
any logic.

### State machine

The pet's behaviour is an explicit enum plus a transition function. Needs feed
into it: for example, neglected hunger leads to sick, and sick for too long
leads to dead. Life stages are a second, simpler progression driven by age.

### Time

The core never calls `std::chrono::now()`. It only receives `dt` from the
clock interface. This makes simulation tests easy, for example: "after 8
simulated hours without feeding, the pet is hungry."

### Persistence

The storage interface saves the pet together with a timestamp. When the game
starts, it works out how long it was closed and applies that time as one large
`update(dt)`, so the pet notices that you were away.

### Randomness

A seedable random number generator is passed into `Game`. It drives events
such as random sickness or mini-game outcomes, and keeps tests deterministic.

---

## 5. Building

Requirements:

- A C++20 compiler (GCC, Clang or MSVC)
- CMake 3.16 or newer
- SDL3 (only for the graphical frontend)
- Internet access on first configure if tests are enabled (doctest is fetched
  automatically)

```bash
cmake -B build
cmake --build build
```

### CMake options

| Option             | Default | Effect                           |
|--------------------|---------|----------------------------------|
| `TAMA_BUILD_TESTS` | ON      | Build the unit tests             |
| `TAMA_BUILD_SDL`   | OFF     | Build the SDL3 window frontend   |

Example with the SDL frontend enabled:

```bash
cmake -B build -DTAMA_BUILD_SDL=ON
cmake --build build
```

---

## 6. Running

Two separate programs are built from the same core. They are two different
ways to play the same game.

| Program         | What it is                                          |
|-----------------|-----------------------------------------------------|
| `tama_cli`      | Terminal version with text art; control with keys   |
| `tama_sdl_app`  | Window version with sprites and sound (needs SDL3)  |

```bash
./build/tama_cli
./build/tama_sdl_app
```

---

## 7. Testing

Because the core has no hidden dependencies, it can be tested quickly and
reliably.

```bash
ctest --test-dir build --output-on-failure
```

---

## 8. Roadmap

- [ ] Needs decay, with unit tests
- [ ] Pet state machine, with unit tests
- [ ] Terminal frontend
- [ ] Saving and loading with elapsed-time catch-up
- [ ] Evolution and life stages
- [ ] Mini-games
- [ ] SDL3 frontend with sprites and sound
- [ ] Hardware implementation