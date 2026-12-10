#include "pet.h"
#include <algorithm>
#include <iostream>

tamaPet::tamaPet(const NeedDecayRates& rates)
    : needs(rates) {
}

void tamaPet::update(float deltaTime)
{
    needs.update(deltaTime);
}

// Write needs
tamaNeeds& tamaPet::setNeeds()
{
    // to be implemented
    return needs;
}

// Read needs
const tamaNeeds& tamaPet::getNeeds() const {
    return needs;
}

// Fill inventory
void tamaPet::fillInventory(Food& food) {
    tamaInventory.push_back(food);
};

// Actions: Feed
void tamaPet::feed(const std::string& foodType) {
    // Find food in inventory
    auto it = std::find_if(
        tamaInventory.begin(),
        tamaInventory.end(),
        [&foodType](const Food& food) {
            return food.food_type == foodType;
        }
    );

    // Food doesn't exist
    if (it == tamaInventory.end()) {
        std::cout << foodType << "not found in inventory! Your current inventory is listed below. \n";
        // First check if it is empty
        if (tamaInventory.empty()){
            std::cout << "Inventory is empty! \n";
        }
        // print current inventory
        for (const Food& item : tamaInventory) {
            std::cout << "- " << item.food_type << " health buff: " << item.health_buff << "\n";
        }
        std::cout << "\n";
        return;
    }

    // Retrieve the actual Food struct
    const Food& food = *it;

    // Apply health buff
    auto& values = needs.setValues();

    values.hunger = std::clamp(
        values.hunger + food.health_buff,
        0.0f,
        100.0f
    );

    // Remove consumed food
    tamaInventory.erase(it);
}

// Actions: Play
void tamaPet::play() {
    
}

// Actions: Rest
void tamaPet::rest() {
    
}

// Actions: Clean
void tamaPet::clean(){

}