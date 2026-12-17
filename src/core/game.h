#pragma once

#include "platform/terminal_input.h" // needed for the game clock
#include "pet.h"
#include <random>

class GameManager{
    public:
        GameManager();

        bool getGameStatus();
        Clock gameClock;

        const NeedValues& getTamaStatus() const;

        std::string fillInventory(); // Fills inventory with a random food
        std::string feedTama(std::string foodType);
        void stopGame(); 
        void update(float deltaTime);
        // Random device
        std::random_device randomDevice;

    private:
        bool gameRunning = true;
        // Pet
        tamaPet tamaPet; 

        
};

