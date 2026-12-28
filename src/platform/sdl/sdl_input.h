#pragma once

#include <SDL3/SDL.h>

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

class SDLInput {
public:
    using CommandCallback =
        std::function<void(const std::string&)>;

    explicit SDLInput(CommandCallback callback);

    void handleInput();

    bool isRunning() const;
    std::size_t getSelectedIndex() const;

    const std::vector<std::string>& getCommands() const;

private:
    bool running = true;
    std::size_t selectedIndex = 0;

    CommandCallback executeCommand;

    std::vector<std::string> commands = {
        "help",
        "shop",
        "feed",
        "play",
        "rest",
        "clean",
        "status",
        "clear",
        "quit"
    };

    void moveUp();
    void moveDown();
    void selectCommand();
};