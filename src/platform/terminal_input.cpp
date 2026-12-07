#include "terminal_input.h"
#include "terminal_renderer.h"
#include <iostream>
#include <thread>

using namespace std;


// Constructor
TerminalInput::TerminalInput(GameManager& game)
    : commandManager(game, *this)
{
    // Start input thread
    inputThread = thread(&TerminalInput::readUserInput, this);
};

void TerminalInput::drawIntro() {
    std::cout << ACSII::WELCOME_BANNER << "\n";
    std::cout << ACSII::DEV_STATUS << "\n";
    std::cout << "\nType 'help' for available commands.\n";
}

// Destructor
TerminalInput::~TerminalInput() {
    inputRunning = false;
    if (inputThread.joinable()) {
        inputThread.join();
    }
};

// Animations
void TerminalInput::updateAnimationCli() {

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
void TerminalInput::readUserInput() {
    string command;
    // move to a new line so history is easier to read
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
void TerminalInput::handleUserInput() {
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
            // move to a new line so history is easier to read
            std::cout << "\n";
        }
        // Execute outside the lock
        commandManager.executeCommand(command);
    }
};

