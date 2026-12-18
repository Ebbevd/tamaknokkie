#include "terminal_input.h"
#include "core/game.h"
#include "core/minigames.h"

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
// For windows systems we will need some OS specific tools for CLI clearing
#ifdef _WIN32
#include <windows.h>
#endif


// COMMAND MANAGER
CommandManager::CommandManager(GameManager& game, TerminalInput& terminal)
    : game(game), terminal(terminal) {

    commandList = {
        {"help", [this](const std::string&) { helpCommand(); }},
        {"quit", [this](const std::string&) { quitCommand(); }},
        {"clear", [this](const std::string&) { ClearCommand(); }},
        {"shop", [this](const std::string&) { shopCommand(); }},
        {"feed", [this](const std::string& foodType) { feedCommand(foodType); }},
        {"play", [this](const std::string&) { playCommand(); }},
        {"rest", [this](const std::string&) { restCommand(); }},
        {"clean", [this](const std::string&) { cleanCommand(); }},
        {"tama-status", [this](const std::string&) { tamaStatusCommand(); }},
    };
}

void CommandManager::executeCommand(const std::string& command) {
    std::istringstream stream(command);

    std::string commandName;
    std::string argument;

    // Split command and argument
    stream >> commandName;
    std::getline(stream >> std::ws, argument);

    // Do not accept commands if resting exept clear
    if (game.isResting and commandName != "clear"){
        std::cout << " \n Your tama is resting! \n\n";
        return; 
    }

    // Find command
    auto it = commandList.find(commandName);

    if (it != commandList.end()) {
        it->second(argument);
    } else {
        std::cout << "Unknown command: " << commandName << "\n\n";
    }
}

void CommandManager::helpCommand() {
    std::cout << "Available commands:\n";
    std::cout << " help\n";
    std::cout << " quit\n";
    std::cout << " clear\n";
    std::cout << " shop\n";
    std::cout << " feed [food-type]\n";
    std::cout << " play \n";
    std::cout << " rest \n";
    std::cout << " clean \n";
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

void CommandManager::shopCommand() {
    std::string foodType = game.fillInventory();

    if (foodType != "") {
        std::cout << "Went shopping and found a " << foodType << "! \n\n";
    } else {
        std::cout << "The store was out of food! \n\n";
    }
}

void CommandManager::feedCommand(std::string foodType) {
    if (foodType.empty()) {
        std::cout << "Usage: feed [food-type]\n\n";
        return;
    }
    std::string resp = game.feedTama(foodType);
    std::cout << resp;

}

void CommandManager::playCommand(){
    // Start a minigame instance 
    MiniGames miniGame(game);

    //Retrieve the minigame
    std::string resp = miniGame.pick_game();
    std::cout << resp;

    // get the user answer
    std::string const answer = terminal.waitForInput();
    bool won = miniGame.send_answer(answer);

    // give the pet the buf
    game.pet.play(won, miniGame.currentMiniGame.energy_buff);

    if (won) {
        std::cout << "You won congratulations!! \n \n";
    } else {
        std::cout << "You lost :( \n \n";
    }
}

void CommandManager::restCommand() {
    game.letTamaRest(); // Time value set in game header
}

void CommandManager::cleanCommand() {
    int num_right = 0;
    for(int i = 0; i < game.cleaning_questions_asked; i++){
        char expecting = game.cleanTama();
        std::cout << "Quickly, press the following key to clean your tama: " << expecting << " ";
        std::string const answer = terminal.waitForInputWithTimeLimit(game.cleaning_time_limit);
        std::cout << "\n";

        if (std::string(1, expecting) == answer){
            num_right += 1;
        }
    }
    float percentage_right = static_cast<float>(num_right) / game.cleaning_questions_asked;

    if (percentage_right > game.minimal_win_percentage){
        game.pet.clean(game.cleaning_buf); // ok we clean the pet
        std::cout << "Your pet is clean :) \n\n";
    } else {
        std::cout << "Sorry you did not clean your pet well enough! \n\n";
    }

}

void CommandManager::tamaStatusCommand() {
    const NeedValues& status = game.getTamaStatus(); // Get the tama status 

    // Display values with exactly one decimal
    std::cout << std::fixed << std::setprecision(1);

    std::cout << "Hunger " << status.hunger << "% \n";
    std::cout << "Hapiness " << status.happiness << "% \n";
    std::cout << "Energy " << status.energy << "% \n";
    std::cout << "Hygiene " << status.hygiene << "% \n \n";
}

