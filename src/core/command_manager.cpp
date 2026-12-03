#include "game.h"
#include <iostream>

// COMMAND MANAGER
CommandManager::CommandManager(GameManager& game) : game(game) {
    commandList = {
        {"help", [this]() { helpCommand(); }},
        {"quit", [this]() { quitCommand(); }},
        {"status", [this]() { statusCommand(); }}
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
    std::cout << " status\n";
}

void CommandManager::quitCommand() {
    std::cout << "Closing game...\n";
    game.stopGame();
}

void CommandManager::statusCommand() {
    std::cout << "To be implemented!\n";
}