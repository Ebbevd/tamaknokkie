#include <SDL3/SDL.h>
#include <iostream>

int main()
{
    SDL_IOStream* file = SDL_IOFromFile(
        "C:/Windows/win.ini",
        "rb"
    );

    if (!file) {
        std::cout << SDL_GetError() << '\n';
        return 1;
    }

    std::cout << "SUCCESS!\n";

    SDL_CloseIO(file);
    return 0;
}