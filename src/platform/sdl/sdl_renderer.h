#pragma once

#include <SDL3/SDL.h>
#include "core/game.h"

class SDLInterface {

private:
    GameManager& game;

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    bool running = true;

public:
    SDLInterface(GameManager& game);

    bool isRunning() const;

    void handleInput();
    void render();

    ~SDLInterface();
};