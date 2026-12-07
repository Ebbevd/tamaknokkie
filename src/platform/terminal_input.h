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

class CommandManager {
public:
    explicit CommandManager(GameManager& game);

    void executeCommand(const std::string& command);

private:
    GameManager& game;

    std::unordered_map<std::string, std::function<void()>> commandList;

    void helpCommand();
    void quitCommand();
    void tamaStatusCommand();
};

class TerminalInput {
public:
    explicit TerminalInput(GameManager& game);
    ~TerminalInput();

    void updateAnimationCli();
    void handleUserInput();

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