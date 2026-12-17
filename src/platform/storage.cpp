#include "storage.h"

#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;


// Save the entire GameState
bool Storage::save(const GameState& values) {

    json data = {
        {"needs", {
            {"hunger", values.needs.hunger},
            {"happiness", values.needs.happiness},
            {"energy", values.needs.energy},
            {"hygiene", values.needs.hygiene}
        }},
        {"inventory", json::array()}
    };

    // Add each food item to the JSON inventory
    for (const Food& food : values.inventory) {
        data["inventory"].push_back({
            {"food_type", food.food_type},
            {"health_buff", food.health_buff},
            {"chance", food.chance}
        });
    }

    std::ofstream file("save.json");

    if (!file.is_open()) {
        return false;
    }

    file << data.dump(4);
    file.flush();

    return file.good();
}


// Load the entire GameState
bool Storage::load(GameState& values) {

    std::ifstream file("save.json");

    if (!file.is_open()) {
        return false;
    }

    try {
        json data;
        file >> data;

        // Temporary state
        GameState loaded;

        // Load needs
        const auto& needs = data.at("needs");

        loaded.needs.hunger =
            needs.at("hunger").get<float>();

        loaded.needs.happiness =
            needs.at("happiness").get<float>();

        loaded.needs.energy =
            needs.at("energy").get<float>();

        loaded.needs.hygiene =
            needs.at("hygiene").get<float>();

        // Load inventory
        const auto& inventory = data.at("inventory");

        for (const auto& item : inventory) {

            Food food;

            food.food_type =
                item.at("food_type").get<std::string>();

            food.health_buff =
                item.at("health_buff").get<float>();

            food.chance =
                item.at("chance").get<float>();

            loaded.inventory.push_back(food);
        }

        // Only update the state if everything loaded successfully
        values = loaded;

        return true;

    } catch (const json::exception&) {
        return false;
    }
}
