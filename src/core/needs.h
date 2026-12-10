#pragma once
#include <string>
// Each need is a number from 0 to 100 that decays at a configurable rate. 
// The rates live in a data structure, so difficulty can be tuned without changing any logic.

// Inital need values
struct NeedValues {
    float hunger = 100.0f;
    float happiness = 100.0f;
    float energy = 100.0f;
    float hygiene = 100.0f; 
};

// Initial Decay rates (decrease per second)
struct NeedDecayRates {
    float hunger = 0.005f;
    float happiness = 0.002f;
    float energy = 0.003f; 
    float hygiene = 0.006f; 
};

// Initalised Food struct intended to fill with ('food_type', health_buf)
struct Food {
    std::string food_type;
    float health_buff;
    float chance;
};

// Hunger, happiness, energy and hygiene, and how fast they decay
class tamaNeeds{
    public:
        // Consturctor 
        explicit tamaNeeds(
            const NeedDecayRates& rates = NeedDecayRates{}
        );

        // Update method based on elapsed time 
        void update(float deltaTime);

        // Get the current needs
        const NeedValues& getValues() const;
        NeedValues& setValues();

    private:
        NeedValues values;
        NeedDecayRates decayRates;
};