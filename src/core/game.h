#pragma once

#include "platform/clock.h"
#include "pet.h"

#include <unordered_map>
#include <functional>
#include <atomic>
#include <mutex>
#include <queue>
#include <string>
#include <thread>

// first declare an empty CommandManager as we have dependency with GameManager
class GameManager;

class CommandManager {
    public:
        CommandManager(GameManager& game);

        void executeCommand(const std::string& command);

    private:
        GameManager& game;

        std::unordered_map<std::string, std::function<void()>> commandList;

        void helpCommand();
        void quitCommand();
        void gameStatusCommand();
        void tamaStatusCommand();
};

class GameManager{
    public:
        GameManager();
        ~GameManager();

        bool getGameStatus();
        Clock gameClock;

        const NeedValues& getTamaStatus() const;

        void updateAnimationCli();
        void handleUserInput();
        void stopGame();

        void update(float deltaTime);

    private:
        bool gameRunning = true;
        bool animationFrame = false;

        Clock animationClock;
        CommandManager commandManager;

        // Pet
        tamaPet tamaPet; 

        // Command queue
        std::queue<std::string> commandQueue;
        std::mutex commandMutex;

        // Input thread
        std::thread inputThread;
        std::atomic<bool> inputRunning{true};

        void readUserInput();
        void executeCommand(const std::string& command);
};

