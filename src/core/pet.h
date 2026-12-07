#pragma once
#include "needs.h"

class tamaPet{
    public:
        explicit tamaPet(const NeedDecayRates& rates);

        void update(float deltaTime);

        // For modifying needs
        tamaNeeds& setNeeds();

        // For reading needs
        const tamaNeeds& getNeeds() const;

    private:
        tamaNeeds needs;
};