#include "core/game.h"
#include <chrono>

int main() {
    // Main call point
    GameManager game;

    while (game.getGameStatus()) {

        // Update ASCII animation
        game.updateAnimationCli();

        // Process queued commands
        game.handleUserInput();

        // Prevent unnecessary CPU usage
        std::this_thread::sleep_for(
            std::chrono::milliseconds(10)
        );
    }
    return 0;
}