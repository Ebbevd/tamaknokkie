#include "pet.h"

tamaPet::tamaPet(const NeedDecayRates& rates)
    : needs(rates)
{
}

void tamaPet::update(float deltaTime)
{
    needs.update(deltaTime);
}

// Write
tamaNeeds& tamaPet::setNeeds()
{
    // to be implemented
    return needs;
}

// Read
const tamaNeeds& tamaPet::getNeeds() const {
    return needs;
}