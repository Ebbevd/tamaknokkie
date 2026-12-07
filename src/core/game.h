#pragma once

#include "platform/terminal_input.h" // needed for the game clock
#include "pet.h"

class GameManager{
    public:
        GameManager();

        bool getGameStatus();
        Clock gameClock;

        const NeedValues& getTamaStatus() const;

        void stopGame();

        void update(float deltaTime);

    private:
        bool gameRunning = true;
        // Pet
        tamaPet tamaPet; 
};

