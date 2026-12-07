#include "core/game.h"

int main() {
    // Main call point
    GameManager game;

    while (game.getGameStatus()) {
        // intenral clock
        float deltaTime = game.gameClock.restart();

        // Update ASCII animation
        game.updateAnimationCli();

        // Process queued commands
        game.handleUserInput();

        // Update the main game logic 
        game.update(deltaTime);

        // Prevent unnecessary CPU usage
        std::this_thread::sleep_for(
            std::chrono::milliseconds(10)
        );
    }
    return 0;
}