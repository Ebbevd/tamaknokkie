#include "core/game.h"
#include "platform/terminal_input.h"

int main() {
    // Main call point
    GameManager game;
    TerminalInput terminal(game);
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

        // Prevent unnecessary CPU usage
        std::this_thread::sleep_for(
            std::chrono::milliseconds(10)
        );
    }
    return 0;
}