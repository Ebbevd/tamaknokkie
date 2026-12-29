#include "sdl_input.h"
#include <utility>

SDLInput::SDLInput(CommandCallback callback)
    : executeCommand(std::move(callback)) {}

bool SDLInput::isRunning() const { return running; }
std::size_t SDLInput::getSelectedIndex() const { return selectedIndex; }
const std::vector<std::string>& SDLInput::getCommands() const { return commands; }

void SDLInput::moveUp() {
    if (commands.empty()) return;
    selectedIndex = (selectedIndex + commands.size() - 1) % commands.size();
}
void SDLInput::moveDown() {
    if (commands.empty()) return;
    selectedIndex = (selectedIndex + 1) % commands.size();
}
void SDLInput::selectCommand() {
    if (commands.empty()) return;
    const std::string& command = commands[selectedIndex];
    if (command == "quit") { running = false; return; }
    if (executeCommand) executeCommand(command);
}
void SDLInput::handleInput() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) running = false;
        if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
            switch (event.key.key) {
                case SDLK_UP: moveUp(); break;
                case SDLK_DOWN: moveDown(); break;
                case SDLK_RETURN: selectCommand(); break;
                case SDLK_ESCAPE: running = false; break;
                default: break;
            }
        }
        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
            event.button.button == SDL_BUTTON_LEFT) {
            // Coordinates match the three controls in the 480x640 design.
            const float x = event.button.x;
            const float y = event.button.y;
            if (y >= 565 && y <= 617) {
                if (x >= 42 && x <= 160) moveUp();
                else if (x >= 181 && x <= 299) selectCommand();
                else if (x >= 320 && x <= 438) moveDown();
            }
        }
    }
}
