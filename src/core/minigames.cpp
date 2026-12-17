#include "minigames.h"
#include <iostream>
#include <algorithm>

// Constructor
MiniGames::MiniGames(GameManager& manager)
    : gameManager(manager){
}

std::string MiniGames::generate_math_question(){
    // generate two numbers between 1 and 10 
    std::mt19937 gen(gameManager.randomDevice());
    std::uniform_int_distribution<> distrib(1,10);

    int const num_a = distrib(gen);
    int const num_b = distrib(gen);

    // Chose a random sign 
    std::shuffle(signs.begin(), signs.end(), gen);
    std::string const sign  = signs.front();

    // Anwser 
    if (sign == "+"){
        answer = num_a + num_b;
    } else if (sign == "x") {
        answer = num_a * num_b;
    } else if (sign == "-") {
        answer = num_a - num_b;
    }

    // Math question
    question = std::to_string(num_a) + " " + sign + " " + std::to_string(num_b) + " ";
    return question;
}

bool MiniGames::math_game(std::string const guess){
    if (std::to_string(answer) == guess) {
        return true;
    } else {
        return false;
    }
};

std::string MiniGames::pick_game(){
    //TEST 
    std::string resp = generate_math_question();
    return resp;
}

bool MiniGames::send_answer(std::string answer){
    bool won = this->math_game(answer);
    return won;
}