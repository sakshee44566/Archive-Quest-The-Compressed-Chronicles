#pragma once

#include "Character.h"
#include "Combat.h"
#include "Enemy.h"
#include "GameState.h"
#include "Inventory.h"
#include "Quest.h"
#include "World.h"
#include "persistence/SaveManager.h"
#include <memory>

class Game {
public:
    Game();
    void run();

private:
    void mainMenu();
    void newGame();
    void loadGame();
    void gameLoop();
    void showStatus();
    void travel();
    void handleInventory();
    void handleQuests();
    void saveGame();

    GameState state_;
    Inventory inventory_;
    Combat combat_;
    SaveManager saveManager_;
    std::unique_ptr<ICompressor> compressor_; // shared across systems
};

