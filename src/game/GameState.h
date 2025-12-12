#pragma once

#include "Character.h"
#include "Quest.h"
#include <map>
#include <string>
#include <vector>

struct GameState {
    Character player{};
    std::string currentRegionId{"town"};
    std::vector<Quest> quests{};
    std::map<std::string, int> inventoryItems{};
};

