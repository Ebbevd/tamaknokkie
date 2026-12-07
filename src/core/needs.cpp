#include "needs.h"
#include <algorithm>

// Constructor
tamaNeeds::tamaNeeds(const NeedDecayRates& rates) : decayRates(rates){};

// Update needs
void tamaNeeds::update(float deltaTime)
{
    if (deltaTime <= 0.0f) {
        return;
    }

    values.hunger = std::clamp(
        values.hunger - decayRates.hunger * deltaTime,
        0.0f,
        100.0f
    );

    values.happiness = std::clamp(
        values.happiness - decayRates.happiness * deltaTime,
        0.0f,
        100.0f
    );

    values.energy = std::clamp(
        values.energy - decayRates.energy * deltaTime,
        0.0f,
        100.0f
    );

    values.hygiene = std::clamp(
        values.hygiene - decayRates.hygiene * deltaTime,
        0.0f,
        100.0f
    );
}

// Getter
const NeedValues& tamaNeeds::getValues() const
{
    return values;
}

// Actions
void tamaNeeds::feed(float amount)
{
    values.hunger = std::clamp(
        values.hunger + amount,
        0.0f,
        100.0f
    );
}

void tamaNeeds::play(float amount)
{
    values.happiness = std::clamp(
        values.happiness + amount,
        0.0f,
        100.0f
    );
}

void tamaNeeds::rest(float amount)
{
    values.energy = std::clamp(
        values.energy + amount,
        0.0f,
        100.0f
    );
}

void tamaNeeds::clean(float amount)
{
    values.hygiene = std::clamp(
        values.hygiene + amount,
        0.0f,
        100.0f
    );
}