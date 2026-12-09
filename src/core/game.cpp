#include "game.h"

using namespace std;

// Constructor
GameManager::GameManager() : tamaPet(NeedDecayRates{}){
    gameRunning = true;
};

void GameManager::update(float deltaTime)
{
    tamaPet.update(deltaTime);
};

// Game status
bool GameManager::getGameStatus(){
    return gameRunning;
};

// Stop Game
void GameManager::stopGame() {
    gameRunning = false;
}

// Feed tama
void GameManager::feedTama(std::string foodType) {
    
    tamaPet.feed(foodType);
}

// Get tama status
const NeedValues& GameManager::getTamaStatus() const {
    return tamaPet.getNeeds().getValues();
}


