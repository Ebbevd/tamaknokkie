#include "game.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <vector>


using json = nlohmann::json;

using namespace std;

// Helper method that will load food types
std::vector<Food> _loadFood() {
    std::ifstream file("assets/food_types.json");

    if (!file) {
        throw std::runtime_error("Could not open food_types.json");
    }

    json foodData = json::parse(file);

    std::vector<Food> foods;

    for (auto& [foodType, data] : foodData.items()) {
        foods.push_back({
            foodType,
            data.at("buff").get<float>(),
            data.at("chance").get<float>()
        });
    }

    return foods;
}

// Constructor
GameManager::GameManager() : tamaPet(NeedDecayRates{}){
    gameRunning = true;
};

void GameManager::update(float deltaTime)
{
    tamaPet.update(deltaTime);
};

// Game status
bool GameManager::getGameStatus(){
    return gameRunning;
};

// Stop Game
void GameManager::stopGame() {
    gameRunning = false;
}

// Fill inventory
string GameManager::fillInventory() { // MAKE THIS RANDOM!
    auto foods = _loadFood(); // returns a vector of the food types available in assets/food_types.json
    Food pickedFood{};
    // Shuffle the food vector 
    mt19937 g(random_device{}()); 
    shuffle(foods.begin(), foods.end(), g);

    // Pick the food if the chance hits
    for (const auto& food : foods) {
        // Only pick the food if the dist hits 
        bernoulli_distribution dist(food.chance);
        if (dist(g)) {
            pickedFood = food;
            tamaPet.fillInventory(pickedFood);
            return food.food_type;
        }
    }
    // No food was picked.
    return ""; 
}

// Feed tama
std::string GameManager::feedTama(std::string foodType) {
    
    std::string resp = tamaPet.feed(foodType);
    return resp;
}

// Get tama status
const NeedValues& GameManager::getTamaStatus() const {
    return tamaPet.getNeeds().getValues();
}


