#include "Game.h"
#include "../compression/Huffman.h"
#include "../util/Random.h"
#include <iostream>

Game::Game()
    : inventory_(),
      combat_(),
      saveManager_("saves"),
      compressor_(std::make_unique<Huffman>()) {}

void Game::run() {
    mainMenu();
}

void Game::mainMenu() {
    while (true) {
        std::cout << "=== Archive Quest: The Compressed Chronicles (1-day MVP) ===\n";
        std::cout << "1) New Game\n2) Load Game\n3) Quit\n> ";
        int choice{};
        if (!(std::cin >> choice)) {
            return;
        }
        if (choice == 1) {
            newGame();
            gameLoop();
        } else if (choice == 2) {
            loadGame();
            gameLoop();
        } else if (choice == 3) {
            return;
        }
    }
}

void Game::newGame() {
    state_ = GameState{};
    state_.player = Character::createDefault(CharacterClass::Decoder);
    state_.currentRegionId = "town";
    state_.quests.push_back(Quest{"quest_intro", QuestState::Accepted, "Decode the corrupted welcome message."});
    inventory_.reset(compressor_.get());
}

void Game::loadGame() {
    auto loaded = saveManager_.load(*compressor_);
    if (loaded) {
        state_ = *loaded;
        inventory_.reset(compressor_.get());
        inventory_.setLogicalItems(state_.inventoryItems);
        std::cout << "Loaded save.\n";
    } else {
        std::cout << "No save found; starting new game.\n";
        newGame();
    }
}

void Game::gameLoop() {
    while (true) {
        std::cout << "\n[Location: " << state_.currentRegionId << "] ";
        std::cout << "HP: " << state_.player.hp << " | Inventory items: " << inventory_.logicalCount() << "\n";
        std::cout << "1) Travel  2) Inventory  3) Quests  4) Fight  5) Save  6) Status  7) Quit\n> ";
        int choice{};
        if (!(std::cin >> choice)) return;
        switch (choice) {
        case 1:
            travel();
            break;
        case 2:
            handleInventory();
            break;
        case 3:
            handleQuests();
            break;
        case 4: {
            Enemy enemy = Enemy::sample();
            combat_.fight(state_.player, enemy, *compressor_);
            break;
        }
        case 5:
            saveGame();
            break;
        case 6:
            showStatus();
            break;
        case 7:
            return;
        default:
            break;
        }
    }
}

void Game::showStatus() {
    std::cout << "=== Status ===\n";
    std::cout << "Class: " << toString(state_.player.classType) << "\n";
    std::cout << "Level: " << state_.player.level << " | HP: " << state_.player.hp << "\n";
    std::cout << "Compression Efficiency: " << state_.player.compressionEfficiency
              << " | Encoding Speed: " << state_.player.encodingSpeed
              << " | Memory Capacity: " << state_.player.memoryCapacity << "\n";
}

void Game::travel() {
    static const std::vector<std::string> regions = {"town", "cachewood", "ruins"};
    std::cout << "Travel to:\n";
    for (size_t i = 0; i < regions.size(); ++i) {
        std::cout << i + 1 << ") " << regions[i] << "\n";
    }
    std::cout << "> ";
    int choice{};
    if (!(std::cin >> choice)) return;
    if (choice < 1 || choice > static_cast<int>(regions.size())) return;
    state_.currentRegionId = regions[choice - 1];
    std::cout << "You arrive at " << state_.currentRegionId << ".\n";
    if (Random::chance(0.25)) {
        std::cout << "A corruption event occurs! Bits flip in the region data.\n";
    }
}

void Game::handleInventory() {
    while (true) {
        std::cout << "Inventory (" << inventory_.logicalCount() << " items). 1) Add dummy item  2) List  3) Back\n> ";
        int c{};
        if (!(std::cin >> c)) return;
        if (c == 1) {
            std::string id = "data_shard";
            inventory_.addItem(id, 1);
            state_.inventoryItems = inventory_.logicalItems();
            std::cout << "Added " << id << " (stored compressed).\n";
        } else if (c == 2) {
            for (auto &p : inventory_.logicalItems()) {
                std::cout << "- " << p.first << " x" << p.second << "\n";
            }
        } else {
            break;
        }
    }
}

void Game::handleQuests() {
    std::cout << "Quests:\n";
    for (auto &q : state_.quests) {
        std::cout << "- [" << toString(q.state) << "] " << q.id << ": " << q.description << "\n";
    }
    if (!state_.quests.empty()) {
        std::cout << "Attempting to decode quest text using Huffman...\n";
        const auto &desc = state_.quests.front().description;
        auto compressed = compressor_->compress(std::vector<uint8_t>(desc.begin(), desc.end()));
        auto decoded = compressor_->decompress(compressed);
        std::string restored(decoded.begin(), decoded.end());
        std::cout << "Decoded: " << restored << "\n";
    }
}

void Game::saveGame() {
    state_.inventoryItems = inventory_.logicalItems();
    saveManager_.save(state_, *compressor_);
}

