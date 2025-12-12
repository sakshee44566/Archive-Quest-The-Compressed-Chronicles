#pragma once

#include <string>

enum class CorruptionState { Clean, Corrupted };

struct Enemy {
    std::string name;
    int hp;
    int atk;
    int def;
    CorruptionState corruption{CorruptionState::Clean};

    static Enemy sample();
};

