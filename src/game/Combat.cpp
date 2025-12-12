#include "Combat.h"
#include "../util/Random.h"
#include <iostream>
#include <vector>

void Combat::fight(Character &player, Enemy enemy, ICompressor &compressor) {
    std::cout << "Encounter: " << enemy.name << " (Corrupted)\n";
    while (player.hp > 0 && enemy.hp > 0) {
        double initiative = player.encodingSpeed + Random::range(0, 2);
        double enemyInit = 4 + Random::range(0, 3);
        bool playerFirst = initiative >= enemyInit;

        auto compressBlob = std::vector<uint8_t>{'d','a','t','a'};
        auto compressed = compressor.compress(compressBlob);
        double ratio = static_cast<double>(compressBlob.size()) /
                       std::max<size_t>(1, compressed.size());

        if (playerFirst) {
            int dmg = static_cast<int>(player.atk * (0.8 + 0.2 * ratio)) - enemy.def;
            if (dmg < 1) dmg = 1;
            enemy.hp -= dmg;
            std::cout << "You Compress Strike for " << dmg << " bit-damage. Enemy HP: " << enemy.hp << "\n";
        } else {
            int dmg = enemy.atk - player.def;
            if (dmg < 1) dmg = 1;
            player.hp -= dmg;
            std::cout << enemy.name << " hits you for " << dmg << ". HP: " << player.hp << "\n";
        }
    }

    if (player.hp <= 0) {
        std::cout << "You were fragmented. Reload a save to continue.\n";
    } else {
        std::cout << "Enemy data collapsed. Victory!\n";
    }
}

