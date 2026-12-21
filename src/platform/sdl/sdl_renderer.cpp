#include "sdl_renderer.h"

#include <stdexcept>

SDLInterface::SDLInterface(GameManager& game)
    : game(game)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(SDL_GetError());
    }

    window = SDL_CreateWindow(
        "Tamaknokkie",
        800,
        600,
        0
    );

    if (!window) {
        SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }

    renderer = SDL_CreateRenderer(window, nullptr);

    if (!renderer) {
        SDL_DestroyWindow(window);
        SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }
}

bool SDLInterface::isRunning() const {
    return running;
}

void SDLInterface::handleInput() {

    SDL_Event event;

    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }

        if (event.type == SDL_EVENT_KEY_DOWN) {

            switch (event.key.key) {

                case SDLK_ESCAPE:
                    running = false;
                    break;

                default:
                    break;
            }
        }
    }
}

void SDLInterface::render() {

    SDL_SetRenderDrawColor(
        renderer, 30, 30, 30, 255
    );

    SDL_RenderClear(renderer);

    // Temporary pet rectangle
    SDL_FRect pet = {
        300.0f,
        200.0f,
        100.0f,
        100.0f
    };

    SDL_SetRenderDrawColor(
        renderer, 255, 200, 100, 255
    );

    SDL_RenderFillRect(renderer, &pet);

    SDL_RenderPresent(renderer);
}

SDLInterface::~SDLInterface() {

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}