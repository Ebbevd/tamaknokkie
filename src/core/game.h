#include "platform/clock.h"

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
    private:
        GameManager& game;

        std::unordered_map<std::string, std::function<void()>> commandList;

        void helpCommand();
        void quitCommand();
        void statusCommand();

    public:
        CommandManager(GameManager& game);

        void executeCommand(const std::string& command);
};

class GameManager{
    public:
        GameManager();
        ~GameManager();

        bool getGameStatus();

        void updateAnimationCli();
        void handleUserInput();
        void stopGame();

    private:
        bool gameRunning = true;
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
        void executeCommand(const std::string& command);
};

