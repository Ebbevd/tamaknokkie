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

        // Get the entire inventory
        const std::vector<Food>& getInventory() const;

        // Replace the entire inventory
        void setInventory(const std::vector<Food>& inventory);

        // For reading needs
        const tamaNeeds& getNeeds() const;

        // Methods to modify the individual needs 
        std::string feed(const std::string& foodType);
        void play(bool won, float buff);
        void rest();
        void clean();

    private:
        tamaNeeds needs;
        std::vector<Food> tamaInventory;
};