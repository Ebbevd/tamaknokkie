#include <chrono>
#include <thread>
#include <string>

#include "core/game.h"
#include "platform/storage.h"

#include "platform/sdl/sdl_input.h"
#include "platform/sdl/sdl_renderer.h"

int main() {

    // Main game
    GameManager game;

    // Load previous save
    GameState savedValues;

    if (Storage::load(savedValues)) {
        game.setState(savedValues);
    }

    // SDL renderer
    SDLRenderer graphics;

    // SDL input
    SDLInput input([&game](const std::string& command) {

        // TODO: Connect commands to GameManager
        // without changing core game logic.

        (void)game;
        (void)command;
    });

    auto lastSave = std::chrono::steady_clock::now();

    // Main game loop
    while (game.getGameStatus() && input.isRunning()) {

        // Internal clock
        float deltaTime = game.gameClock.restart();

        // Process SDL events
        input.handleInput();

        if (!input.isRunning()) {
            break;
        }

        // Update game logic
        game.update(deltaTime);

        // Render SDL interface
        graphics.render(input);

        // Save every 30 seconds
        auto now = std::chrono::steady_clock::now();

        if (now - lastSave >= std::chrono::seconds(30)) {

            Storage::save(game.getState());

            lastSave = now;
        }

        // Prevent unnecessary CPU usage
        std::this_thread::sleep_for(
            std::chrono::milliseconds(10)
        );
    }

    // Final save
    Storage::save(game.getState());

    return 0;
}
