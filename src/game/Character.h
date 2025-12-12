#pragma once

#include <string>

enum class CharacterClass { Decoder, Archivist, BitWarrior };

inline std::string toString(CharacterClass c) {
    switch (c) {
    case CharacterClass::Decoder: return "Decoder";
    case CharacterClass::Archivist: return "Archivist";
    case CharacterClass::BitWarrior: return "BitWarrior";
    }
    return "Unknown";
}

struct Character {
    CharacterClass classType{CharacterClass::Decoder};
    int level{1};
    int hp{30};
    int atk{6};
    int def{4};
    int compressionEfficiency{1};
    int encodingSpeed{5};
    int memoryCapacity{10};

    static Character createDefault(CharacterClass c);
};

