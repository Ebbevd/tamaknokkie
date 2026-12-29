#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "sdl_input.h"
#include <string>

class SDLRenderer {
public:
    SDLRenderer();
    ~SDLRenderer();
    SDLRenderer(const SDLRenderer&) = delete;
    SDLRenderer& operator=(const SDLRenderer&) = delete;
    void render(const SDLInput& input);
private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    TTF_Font* font = nullptr;
    void drawText(const std::string& text, float x, float y, SDL_Color color);
    void drawCenteredText(const std::string& text, float centerX, float y, SDL_Color color);
    void fillRect(float x, float y, float w, float h, SDL_Color color);
    void outlineRect(float x, float y, float w, float h, SDL_Color color);
};
