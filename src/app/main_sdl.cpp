#include <chrono>
#include <thread>

#include "core/game.h"
#include "platform/sdl/sdl_renderer.h"
#include "platform/storage.h"

int main() {

    // Main game
    GameManager game;

    // SDL interface
    SDLInterface graphics(game);

    // Load previous save
    GameState savedValues;

    if (Storage::load(savedValues)) {
        game.setState(savedValues);
    }

    auto lastSave = std::chrono::steady_clock::now();

    // Main game loop
    while (game.getGameStatus() && graphics.isRunning()) {

        // Internal clock
        float deltaTime = game.gameClock.restart();

        // Process SDL events
        graphics.handleInput();

        // Update game logic
        game.update(deltaTime);

        // Render graphics
        graphics.render();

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