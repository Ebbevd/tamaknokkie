#pragma once
#include "game.h"
#include <vector>
#include <string>
#include <functional>

struct MiniGametypes {
    std::string game_type;
    float energy_buff;
};

class MiniGames {
    public:
        explicit MiniGames(GameManager& manager);
        bool math_game(std::string const guess);
        std::string generate_math_question();
        std::string pick_game();
        bool send_answer(std::string anwser);

        MiniGametypes currentMiniGame;
        
    private:
        GameManager& gameManager;
        std::vector<MiniGametypes> miniGameTypesVector;
        
        // Math game related
        std::vector<std::string> signs = {"+", "-", "x"};
        std::string question;
        int answer = 0;
};