#include "game.h"
#include <iostream>
#include <iomanip>

// COMMAND MANAGER
CommandManager::CommandManager(GameManager& game) : game(game) {
    commandList = {
        {"help", [this]() { helpCommand(); }},
        {"quit", [this]() { quitCommand(); }},
        {"game-status", [this]() { gameStatusCommand(); }},
        {"tama-status", [this]() { tamaStatusCommand(); }},
    };
}

void CommandManager::executeCommand(const std::string& command) {
    auto it = commandList.find(command);
    if (it != commandList.end()) {
        it->second();
    } else {
        std::cout << "Unknown command: " << command << "\n";
    }
}

void CommandManager::helpCommand() {
    std::cout << "Available commands:\n";
    std::cout << " help\n";
    std::cout << " quit\n";
    std::cout << " game-status\n";
    std::cout << " tama-status \n";
}

void CommandManager::quitCommand() {
    std::cout << "Closing game...\n";
    game.stopGame();
}

void CommandManager::gameStatusCommand() {
    bool status = game.getGameStatus();
    if (status == true) {
        std::cout << "Game is opperational. \n";
    } else {
        std::cout << "Game ran into issues! See if a restart fixes it! \n";
    }
}

void CommandManager::tamaStatusCommand() {
    const NeedValues& status = game.getTamaStatus(); // Get the tama status 

    // Display values with exactly one decimal
    std::cout << std::fixed << std::setprecision(1);

    std::cout << "Hunger " << status.hunger << "% \n";
    std::cout << "Hapiness " << status.happiness << "% \n";
    std::cout << "Energy " << status.energy << "% \n";
    std::cout << "Hygiene " << status.hygiene << "% \n";
};