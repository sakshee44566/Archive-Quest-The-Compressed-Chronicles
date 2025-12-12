#pragma once

#include "Character.h"
#include "Enemy.h"
#include "../compression/ICompressor.h"

class Combat {
public:
    void fight(Character &player, Enemy enemy, ICompressor &compressor);
};

