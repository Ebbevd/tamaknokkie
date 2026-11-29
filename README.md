# tamaknokkie
c++ custom tamagochi.


## 1. Suggested architecture 
tamaknokkie/
├── CMakeLists.txt
├── assets/                  # sprites, sounds (SDL frontend)
├── src/
│   ├── core/                # pure logic, no I/O, no real clock
│   │   ├── pet.{h,cpp}              # the pet's data: stats, age, life stage
│   │   ├── needs.{h,cpp}            # hunger, happiness, energy, hygiene decay
│   │   ├── pet_state_machine.{h,cpp}  # idle, eating, sleeping, sick, dead...
│   │   ├── action.h                 # enum: Feed, Play, Clean, Sleep, Heal
│   │   └── game.{h,cpp}             # ties it together; update(dt) + handle(action)
│   ├── platform/            # interfaces + concrete implementations
│   │   ├── IRenderer.h, IInput.h, IClock.h, IStorage.h
│   │   ├── SystemClock, FileStorage, TerminalInput, TerminalRenderer
│   │   └── sdl/             # optional SDL2 versions
│   └── app/
│       ├── main_cli.cpp
│       └── main_sdl.cpp
└── tests/