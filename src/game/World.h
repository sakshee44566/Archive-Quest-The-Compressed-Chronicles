#pragma once

#include <string>

struct Region {
    std::string id;
    std::string name;
    std::string description;
};

class World {
public:
    Region getRegion(const std::string &id) const;
};

