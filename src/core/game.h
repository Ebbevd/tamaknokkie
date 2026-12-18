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
        
        // Resting
        bool isResting = false;
        void letTamaRest(); 
        void updateRest();
        
        // Cleaning 
        int const cleaning_questions_asked = 4;
        float const minimal_win_percentage = 0.5f;
        float const cleaning_buf = 5.0f;
        float const cleaning_time_limit = 1.0f; // seconds
        char cleanTama();
        std::vector<char> quickTimeCLIKeys = {'w', 'a', 's', 'd'};

        // Random device
        std::random_device randomDevice;

        // Pet
        tamaPet pet; 

    private:
        bool gameRunning = true;

        // Resting
        int const tamaRestTime = 60000; // Time in MS
        float const restBuf = 5.0f;
        

        
};

