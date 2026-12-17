// WHAT NEEDS TO BE STORED?
// 1. State of Game in main.cpp
// pull this state from storage in main.cpp
// Saves happen every loop (fast save)#pragma once
#include "core/game.h"

class Storage {
public:
    static bool save(const GameState& values);
    static bool load(GameState& values);
};