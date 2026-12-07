#include "game.h"
#include "ACSII.h"
#include <iostream>

using namespace std;

// Constructor
GameManager::GameManager()
    : commandManager(*this),
      tamaPet(NeedDecayRates{}){
    gameRunning = true;

    cout << ACSII::WELCOME_BANNER << "\n";
    cout << ACSII::DEV_STATUS << "\n";

    cout << "\nType 'help' for available commands.\n";

    // Start input thread
    inputThread = thread(&GameManager::readUserInput, this);
}

// Destructor
GameManager::~GameManager() {
    inputRunning = false;
    if (inputThread.joinable()) {
        inputThread.join();
    }
};

void GameManager::update(float deltaTime)
{
    tamaPet.update(deltaTime);
}

// Game status
bool GameManager::getGameStatus(){
    return gameRunning;
};

// Stop Game
void GameManager::stopGame() {
    gameRunning = false;
}

// get tama status
const NeedValues& GameManager::getTamaStatus() const {
    return tamaPet.getNeeds().getValues();
}

// ASCII animation
void GameManager::updateAnimationCli() {

    if (animationClock.getElapsedMilliseconds() >= 500) {
        animationFrame = !animationFrame;
        // Clear the animation line
        cout << "\r";
        if (animationFrame) {
            cout << " (^_^) > ";
        } else {
            cout << " (o_o) > ";
        }
        cout << flush;
        animationClock.restart();
    }
};

// INPUT THREAD
void GameManager::readUserInput() {
    string command;
    while (inputRunning && getline(cin, command)) {
        // Lock queue
        {
            lock_guard<mutex> lock(commandMutex);
            commandQueue.push(command);
        }

        if (command == "quit") {
            break;
        }
    }
};

// MAIN THREAD
void GameManager::handleUserInput() {
    while (true) {
        std::string command;
        // Retrieve command from queue
        {
            std::lock_guard<mutex> lock(commandMutex);
            if (commandQueue.empty()) {
                break;
            }
            command = std::move(commandQueue.front());
            commandQueue.pop();
        }
        // Execute outside the lock
        commandManager.executeCommand(command);
    }
};


