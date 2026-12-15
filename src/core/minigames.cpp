#include "minigames.h"
#include <iostream>

// Constructor
MiniGames::MiniGames(GameManager& manager, TerminalInput& terminal)
    : gameManager(manager), terminal(terminal){
}

bool MiniGames::math_game(){
    // generate two numbers between 1 and 10 
    // chose a random sign 

    // TEST
    std::cout << "5 x 5 = "; 

    std::string answer = terminal.waitForInput();

    if (answer == "25") {
        return true;
    } else {
        return false;
    }
};

bool MiniGames::pick_game(){

    //TEST 
    bool won = this->math_game();
    return won;
}