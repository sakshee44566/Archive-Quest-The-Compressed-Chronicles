#pragma once

#include "../game/GameState.h"
#include "../compression/ICompressor.h"
#include <string>
#include <memory>

class SaveManager {
public:
    explicit SaveManager(std::string folder);
    void save(const GameState &state, ICompressor &compressor);
    std::unique_ptr<GameState> load(ICompressor &compressor); // Returns nullptr if load fails

private:
    std::string folder_;
};

