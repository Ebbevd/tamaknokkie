#pragma once

#include <string>
#include <thread>
#include <queue>
#include <mutex>
#include <atomic>
#include <unordered_map>
#include <functional>

#include "clock.h"

// Forward declaration
class GameManager;
class TerminalInput;

class CommandManager {
public:
    explicit CommandManager(GameManager& game, TerminalInput& terminal);

    void executeCommand(const std::string& command);

private:
    GameManager& game;
    TerminalInput& terminal;

    std::unordered_map<std::string, std::function<void(const std::string&)>> commandList;


    // Commands
    void helpCommand();
    void quitCommand();
    void ClearCommand();
    void shopCommand();
    void feedCommand(std::string foodType);
    void tamaStatusCommand();
};

class TerminalInput {
public:
    explicit TerminalInput(GameManager& game);
    ~TerminalInput();

    void updateAnimationCli();
    void handleUserInput();
    void drawIntro();

private:
    bool animationFrame = false;

    Clock animationClock;
    CommandManager commandManager;

    // Command queue
    std::queue<std::string> commandQueue;
    std::mutex commandMutex;

    // Input thread
    std::thread inputThread;
    std::atomic<bool> inputRunning{true};

    void readUserInput();
};