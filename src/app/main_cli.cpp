#include "core/game.h"
#include "platform/terminal_input.h"
#include "platform/storage.h"

int main() {
    // Main call point
    GameManager game;
    TerminalInput terminal(game);

    // load save 
    // Load previous needs
    GameState savedValues;

    if (Storage::load(savedValues)) {
        game.setState(savedValues);
    }

    auto lastSave = std::chrono::steady_clock::now();

    // Draw the intro first 
    terminal.drawIntro();
    while (game.getGameStatus()) {
        // intenral clock
        float deltaTime = game.gameClock.restart();
        
        // Update ASCII animation
        terminal.updateAnimationCli();

        // Process queued commands
        terminal.handleUserInput();

        // Update the main game logic 
        game.update(deltaTime);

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