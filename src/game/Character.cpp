#include "Character.h"

Character Character::createDefault(CharacterClass c) {
    Character ch;
    ch.classType = c;
    switch (c) {
    case CharacterClass::Decoder:
        ch.compressionEfficiency = 2;
        ch.encodingSpeed = 6;
        break;
    case CharacterClass::Archivist:
        ch.memoryCapacity = 14;
        ch.def = 5;
        break;
    case CharacterClass::BitWarrior:
        ch.atk = 8;
        ch.hp = 35;
        break;
    }
    return ch;
}

