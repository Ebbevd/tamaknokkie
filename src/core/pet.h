#pragma once
#include "needs.h"
#include <vector>

class tamaPet{
    public:
        explicit tamaPet(const NeedDecayRates& rates);

        void update(float deltaTime);

        // For modifying needs
        tamaNeeds& setNeeds();
        
        // Each pet has an inventory where items can be added
        void fillInventory(Food& food);

        // For reading needs
        const tamaNeeds& getNeeds() const;

        // Methods to modify the individual needs 
        std::string feed(const std::string& foodType);
        void play();
        void rest();
        void clean();

    private:
        tamaNeeds needs;
        std::vector<Food> tamaInventory;
};