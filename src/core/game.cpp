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

// get tama status
const NeedValues& GameManager::getTamaStatus() const {
    return tamaPet.getNeeds().getValues();
}


