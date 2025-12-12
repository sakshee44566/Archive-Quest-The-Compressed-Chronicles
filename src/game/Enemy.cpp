#include "Enemy.h"

Enemy Enemy::sample() {
    Enemy e;
    e.name = "Bloat Slime";
    e.hp = 18;
    e.atk = 5;
    e.def = 2;
    e.corruption = CorruptionState::Corrupted;
    return e;
}

