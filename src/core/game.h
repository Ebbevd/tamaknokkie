#pragma once

#include "platform/terminal_input.h" // needed for the game clock
#include "pet.h"
#include <random>

// Game state 
struct GameState {
    NeedValues needs;
    std::vector<Food> inventory;
};

class GameManager{
    public:
        GameManager();

        bool getGameStatus();
        Clock gameClock;

        // Game State
        GameState getState() const;
        void setState(const GameState& state);

        // Tama status (needs values)
        const NeedValues& getTamaStatus() const;
        void setTamaStatus(const NeedValues& values);

        // Tama inventory
        std::string fillInventory(); // Fills inventory with a random food
        std::string feedTama(std::string foodType);

        void stopGame(); 
        void update(float deltaTime);

        // Random device
        std::random_device randomDevice;

        // Pet
        tamaPet pet; 

    private:
        bool gameRunning = true;
        

        
};

