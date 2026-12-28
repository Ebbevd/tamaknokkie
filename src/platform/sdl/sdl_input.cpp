#include "sdl_input.h"

#include <utility>

SDLInput::SDLInput(CommandCallback callback)
    : executeCommand(std::move(callback))
{
}

bool SDLInput::isRunning() const {
    return running;
}

std::size_t SDLInput::getSelectedIndex() const {
    return selectedIndex;
}

const std::vector<std::string>&
SDLInput::getCommands() const {
    return commands;
}

void SDLInput::moveUp() {

    if (commands.empty()) {
        return;
    }

    if (selectedIndex == 0) {
        selectedIndex = commands.size() - 1;
    } else {
        --selectedIndex;
    }
}

void SDLInput::moveDown() {

    if (commands.empty()) {
        return;
    }

    selectedIndex =
        (selectedIndex + 1) % commands.size();
}

void SDLInput::selectCommand() {

    if (commands.empty()) {
        return;
    }

    const std::string& command = commands[selectedIndex];

    if (command == "quit") {
        running = false;
        return;
    }

    if (executeCommand) {
        executeCommand(command);
    }
}

void SDLInput::handleInput() {

    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }

        if (event.type == SDL_EVENT_KEY_DOWN &&
            !event.key.repeat) {

            switch (event.key.key) {

                case SDLK_UP:
                    moveUp();
                    break;

                case SDLK_DOWN:
                    moveDown();
                    break;

                case SDLK_RETURN:
                    selectCommand();
                    break;

                case SDLK_ESCAPE:
                    running = false;
                    break;

                default:
                    break;
            }
        }

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
            event.button.button == SDL_BUTTON_LEFT) {

            const float x = event.button.x;
            const float y = event.button.y;

            // Up button
            if (x >= 50 && x <= 170 &&
                y >= 480 && y <= 530) {
                moveUp();
            }

            // Down button
            else if (x >= 190 && x <= 310 &&
                     y >= 480 && y <= 530) {
                moveDown();
            }

            // Select button
            else if (x >= 330 && x <= 450 &&
                     y >= 480 && y <= 530) {
                selectCommand();
            }
        }
    }
}