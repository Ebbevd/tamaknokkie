#include "terminal_input.h"
#include "core/game.h"

#include <iostream>
#include <iomanip>

// For windows systems we will need some OS specific tools for CLI clearing
#ifdef _WIN32
#include <windows.h>
#endif


// COMMAND MANAGER
CommandManager::CommandManager(GameManager& game, TerminalInput& terminal) : game(game), terminal(terminal) {
    commandList = {
        {"help", [this]() { helpCommand(); }},
        {"quit", [this]() { quitCommand(); }},
        {"clear", [this]() { ClearCommand(); }},
        {"tama-status", [this]() { tamaStatusCommand(); }},
    };
}

void CommandManager::executeCommand(const std::string& command) {
    auto it = commandList.find(command);
    if (it != commandList.end()) {
        it->second();
    } else {
        std::cout << "Unknown command: " << command << "\n \n";
    }
}

void CommandManager::helpCommand() {
    std::cout << "Available commands:\n";
    std::cout << " help\n";
    std::cout << " quit\n";
    std::cout << " clear\n";
    std::cout << " tama-status \n \n";
}

void CommandManager::quitCommand() {
    std::cout << "Closing game...\n \n";
    game.stopGame();
}

void CommandManager::ClearCommand() {
    #ifdef _WIN32
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;

        if (hConsole != INVALID_HANDLE_VALUE &&
            GetConsoleMode(hConsole, &mode)) {

            SetConsoleMode(
                hConsole,
                mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
            );
        }
    #endif

    // Clear screen, scrollback and reset cursor
    std::cout << "\033[H\033[2J\033[3J" << std::flush;

    terminal.drawIntro();
}

void CommandManager::tamaStatusCommand() {
    const NeedValues& status = game.getTamaStatus(); // Get the tama status 

    // Display values with exactly one decimal
    std::cout << std::fixed << std::setprecision(1);

    std::cout << "Hunger " << status.hunger << "% \n";
    std::cout << "Hapiness " << status.happiness << "% \n";
    std::cout << "Energy " << status.energy << "% \n";
    std::cout << "Hygiene " << status.hygiene << "% \n \n";
};