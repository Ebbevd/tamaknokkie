#include "sdl_renderer.h"
#include <stdexcept>
#include <iostream>

namespace {
constexpr float W = 480.0f;
constexpr float H = 640.0f;
constexpr SDL_Color background{23, 39, 49, 255};
constexpr SDL_Color panel{35, 57, 65, 255};
constexpr SDL_Color muted{151, 178, 178, 255};
constexpr SDL_Color cream{246, 237, 206, 255};
constexpr SDL_Color accent{247, 194, 111, 255};
constexpr SDL_Color outline{83, 117, 116, 255};
}

SDLRenderer::SDLRenderer() {
    if (!SDL_Init(SDL_INIT_VIDEO)) throw std::runtime_error(SDL_GetError());
    window = SDL_CreateWindow("Tamaknokkie", static_cast<int>(W), static_cast<int>(H), 0);
    if (!window) { SDL_Quit(); throw std::runtime_error(SDL_GetError()); }
    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_DestroyWindow(window); SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }
    if (!TTF_Init()) {
        SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window); SDL_Quit();
        throw std::runtime_error(SDL_GetError());
    }
    font = TTF_OpenFont("assets/fonts/CANDARA.TTF", 24.0f);
    if (!font) {
        std::cerr << "Failed to load font: " << SDL_GetError() << '\n';
        TTF_Quit(); SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window); SDL_Quit();
        throw std::runtime_error("Failed to load font");
    }
}
SDLRenderer::~SDLRenderer() {
    if (font) TTF_CloseFont(font);
    TTF_Quit();
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}
void SDLRenderer::fillRect(float x, float y, float w, float h, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_FRect r{x, y, w, h};
    SDL_RenderFillRect(renderer, &r);
}
void SDLRenderer::outlineRect(float x, float y, float w, float h, SDL_Color c) {
    SDL_SetRenderDrawColor(renderer, c.r, c.g, c.b, c.a);
    SDL_FRect r{x, y, w, h};
    SDL_RenderRect(renderer, &r);
}
void SDLRenderer::drawText(const std::string& text, float x, float y, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), 0, color);
    if (!surface) return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture) {
        SDL_FRect dest{x, y, static_cast<float>(surface->w), static_cast<float>(surface->h)};
        SDL_RenderTexture(renderer, texture, nullptr, &dest);
        SDL_DestroyTexture(texture);
    }
    SDL_DestroySurface(surface);
}
void SDLRenderer::drawCenteredText(const std::string& text, float centerX, float y, SDL_Color color) {
    int w = 0, h = 0;
    if (TTF_GetStringSize(font, text.c_str(), 0, &w, &h))
        drawText(text, centerX - static_cast<float>(w) / 2.0f, y, color);
}
void SDLRenderer::render(const SDLInput& input) {
    SDL_SetRenderDrawColor(renderer, background.r, background.g, background.b, 255);
    SDL_RenderClear(renderer);

    // Header
    fillRect(0, 0, W, 78, panel);
    drawCenteredText("TAMAKNOKKIE", W / 2, 17, cream);
    fillRect(190, 61, 100, 3, accent);

    // Spacious character stage. Reserved for future sprite rendering.
    fillRect(24, 94, 432, 322, panel);
    outlineRect(24, 94, 432, 322, outline);
    fillRect(47, 386, 386, 2, outline);
    drawCenteredText("CHARACTER AREA", W / 2, 239, muted);

    // Three-slot carousel: previous / current / next.
    drawCenteredText("CHOOSE ACTION", W / 2, 431, muted);
    const auto& commands = input.getCommands();
    if (!commands.empty()) {
        const std::size_t n = commands.size();
        const std::size_t selected = input.getSelectedIndex() % n;
        const std::string& previous = commands[(selected + n - 1) % n];
        const std::string& current = commands[selected];
        const std::string& next = commands[(selected + 1) % n];
        drawCenteredText(previous, 90, 494, muted);
        fillRect(155, 472, 170, 62, accent);
        outlineRect(159, 476, 162, 54, background);
        drawCenteredText(current, 240, 485, background);
        drawCenteredText(next, 390, 494, muted);
    }

    // Button hitboxes intentionally align with SDLInput mouse handling.
    fillRect(42, 565, 118, 52, panel);
    fillRect(181, 565, 118, 52, accent);
    fillRect(320, 565, 118, 52, panel);
    outlineRect(42, 565, 118, 52, outline);
    outlineRect(320, 565, 118, 52, outline);
    drawCenteredText("UP", 101, 574, cream);
    drawCenteredText("SELECT", 240, 574, background);
    drawCenteredText("DOWN", 379, 574, cream);
    SDL_RenderPresent(renderer);
}
