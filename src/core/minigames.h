#pragma once
#include "game.h"
#include <vector>
#include <string>
#include <functional>


class MiniGames {
    public:
        explicit MiniGames(GameManager& manager, TerminalInput& terminal);
        bool math_game();
        bool pick_game();
        
    private:
        GameManager& gameManager;
        TerminalInput& terminal;
        std::vector<std::string> signs = {"+", "-", "x"};
        
};