#include "terminal_input.h"
#include "core/game.h"

#include <iostream>
#include <iomanip>


// COMMAND MANAGER
CommandManager::CommandManager(GameManager& game) : game(game) {
    commandList = {
        {"help", [this]() { helpCommand(); }},
        {"quit", [this]() { quitCommand(); }},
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
    std::cout << " tama-status \n \n";
}

void CommandManager::quitCommand() {
    std::cout << "Closing game...\n \n";
    game.stopGame();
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