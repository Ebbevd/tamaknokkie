#pragma once
#include "game.h"
#include <vector>
#include <string>
#include <functional>


class MiniGames {
    public:
        explicit MiniGames(GameManager& manager);
        bool math_game(std::string const guess);
        std::string generate_math_question();
        std::string pick_game();
        bool send_answer(std::string anwser);
        
    private:
        GameManager& gameManager;

        // Math game related
        std::vector<std::string> signs = {"+", "-", "x"};
        std::string question;
        int answer = 0;
};