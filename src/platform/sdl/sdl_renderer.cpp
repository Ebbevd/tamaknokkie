#include "sdl_renderer.h"

#include <stdexcept>
#include <filesystem>
#include <windows.h>
#include <iostream>
#include <fstream>

SDLRenderer::SDLRenderer() {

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

    if (!TTF_Init()) {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }

    font = TTF_OpenFont(
        "assets/fonts/CANDARA.TTF",
        24.0f
    );

    if (!font) {
        std::cerr << "Failed to load font: "
                << SDL_GetError() << '\n';

        throw std::runtime_error(
            std::string("Failed to load font: ") +
            SDL_GetError()
        );
    }
}

SDLRenderer::~SDLRenderer() {

    TTF_CloseFont(font);
    TTF_Quit();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}

void SDLRenderer::drawText(
    const std::string& text,
    float x,
    float y,
    SDL_Color color
) {

    SDL_Surface* surface =
        TTF_RenderText_Blended(
            font,
            text.c_str(),
            0,
            color
        );

    if (!surface) {
        return;
    }

    SDL_Texture* texture =
        SDL_CreateTextureFromSurface(renderer, surface);

    if (texture) {

        SDL_FRect destination = {
            x,
            y,
            static_cast<float>(surface->w),
            static_cast<float>(surface->h)
        };

        SDL_RenderTexture(
            renderer,
            texture,
            nullptr,
            &destination
        );

        SDL_DestroyTexture(texture);
    }

    SDL_DestroySurface(surface);
}

void SDLRenderer::drawButton(
    const std::string& label,
    float x,
    float y,
    float width,
    float height
) {

    SDL_FRect button = {
        x, y, width, height
    };

    SDL_SetRenderDrawColor(
        renderer, 70, 100, 160, 255
    );

    SDL_RenderFillRect(renderer, &button);

    drawText(
        label,
        x + 15,
        y + 10,
        {255, 255, 255, 255}
    );
}

void SDLRenderer::render(const SDLInput& input) {

    // Background
    SDL_SetRenderDrawColor(
        renderer, 30, 30, 40, 255
    );

    SDL_RenderClear(renderer);

    // Title
    drawText(
        "Tamaknokkie",
        50,
        30,
        {255, 220, 100, 255}
    );

    // Commands
    const auto& commands = input.getCommands();

    for (std::size_t i = 0; i < commands.size(); ++i) {

        const float y = 100.0f + static_cast<float>(i) * 38.0f;

        const bool selected =
            i == input.getSelectedIndex();

        if (selected) {

            SDL_FRect highlight = {
                45, y - 3, 300, 35
            };

            SDL_SetRenderDrawColor(
                renderer, 70, 70, 110, 255
            );

            SDL_RenderFillRect(renderer, &highlight);
        }

        drawText(
            commands[i],
            60,
            y,
            selected
                ? SDL_Color{255, 255, 100, 255}
                : SDL_Color{220, 220, 220, 255}
        );
    }

    // Three control buttons
    drawButton("Up", 50, 480, 120, 50);
    drawButton("Down", 190, 480, 120, 50);
    drawButton("Select", 330, 480, 120, 50);

    SDL_RenderPresent(renderer);
}