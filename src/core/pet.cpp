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
std::string tamaPet::feed(const std::string& foodType) {
    // Find food in inventory
    auto it = std::find_if(
        tamaInventory.begin(),
        tamaInventory.end(),
        [&foodType](const Food& food) {
            return food.food_type == foodType;
        }
    );

    // Food doesn't exist
    std::string message = ""; 
    if (it == tamaInventory.end()) {
        message = foodType + " not found in inventory! Your current inventory is listed below. \n\n";
        // First check if it is empty
        if (tamaInventory.empty()){
            message = " Inventory is empty! \n\n";
        }
        // print current inventory
        for (const Food& item : tamaInventory) {
            message += " - " + item.food_type + " health buff: " + std::to_string(item.health_buff) + "\n \n";
        }
        return message;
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

    return message;
}

const std::vector<Food>& tamaPet::getInventory() const {
    return tamaInventory;
}

void tamaPet::setInventory(const std::vector<Food>& inventory) {
    tamaInventory = inventory;
}

// Actions: Play
void tamaPet::play(bool won, float buff) {
    // play command will give energy
    if (won){
        // won the game will receive buff to energy
        auto& values = needs.setValues();
        values.happiness += buff;
    }
}

// Actions: Rest
void tamaPet::rest(float const buff) { 
    // Give resting buff
    auto& values = needs.setValues();
    values.energy += buff;
}

// Actions: Clean
void tamaPet::clean(float const buff){
    // Give cleaning buff
    auto& values = needs.setValues();
    values.hygiene += buff;
}