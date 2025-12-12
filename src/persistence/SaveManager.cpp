#include "SaveManager.h"
#include "../compression/Huffman.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define mkdir(path, mode) _mkdir(path)
#endif

SaveManager::SaveManager(std::string folder) : folder_(std::move(folder)) {
    // Simple directory creation - works on Windows/Linux
    mkdir(folder_.c_str(), 0755);
}

void SaveManager::save(const GameState &state, ICompressor &compressor) {
    std::ostringstream oss;
    oss << state.player.level << "," << state.player.hp << "," << state.player.atk << "," << state.player.def << ",";
    oss << static_cast<int>(state.player.classType) << ",";
    oss << state.currentRegionId << ";";
    for (auto &q : state.quests) {
        oss << q.id << "|" << static_cast<int>(q.state) << "|" << q.description << ",";
    }
    oss << ";";
    for (auto &p : state.inventoryItems) {
        oss << p.first << ":" << p.second << ",";
    }
    std::string raw = oss.str();
    auto compressed = compressor.compress(std::vector<uint8_t>(raw.begin(), raw.end()));
    std::ofstream out(folder_ + "/slot1.aq", std::ios::binary);
    out.write(reinterpret_cast<const char *>(compressed.data()), static_cast<std::streamsize>(compressed.size()));
    std::cout << "Game saved (" << compressor.name() << ").\n";
}

std::unique_ptr<GameState> SaveManager::load(ICompressor &compressor) {
    std::ifstream in(folder_ + "/slot1.aq", std::ios::binary);
    if (!in) return nullptr;
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(in)), {});
    auto decompressed = compressor.decompress(bytes);
    std::string raw(decompressed.begin(), decompressed.end());
    std::istringstream iss(raw);
    GameState st;
    char comma;
    iss >> st.player.level >> comma >> st.player.hp >> comma >> st.player.atk >> comma >> st.player.def >> comma;
    int cls;
    iss >> cls >> comma;
    st.player.classType = static_cast<CharacterClass>(cls);
    std::getline(iss, st.currentRegionId, ';');
    std::string questsPart;
    std::getline(iss, questsPart, ';');
    std::istringstream qss(questsPart);
    std::string qtok;
    while (std::getline(qss, qtok, ',')) {
        if (qtok.empty()) continue;
        std::istringstream entry(qtok);
        std::string id, desc;
        std::getline(entry, id, '|');
        std::string stateStr;
        std::getline(entry, stateStr, '|');
        std::getline(entry, desc, '|');
        st.quests.push_back(Quest{id, static_cast<QuestState>(std::stoi(stateStr)), desc});
    }
    std::string invPart;
    std::getline(iss, invPart, ';');
    std::istringstream invss(invPart);
    std::string itok;
    while (std::getline(invss, itok, ',')) {
        if (itok.empty()) continue;
        auto pos = itok.find(':');
        if (pos != std::string::npos) {
            st.inventoryItems[itok.substr(0, pos)] = std::stoi(itok.substr(pos + 1));
        }
    }
    return std::make_unique<GameState>(st);
}

