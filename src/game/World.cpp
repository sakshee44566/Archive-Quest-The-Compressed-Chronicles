#include "World.h"

Region World::getRegion(const std::string &id) const {
    if (id == "cachewood") {
        return {"cachewood", "Cachewood Forest", "Trees hum with compressed whispers."};
    }
    if (id == "ruins") {
        return {"ruins", "Fragmented Ruins", "Data shards float in the air."};
    }
    return {"town", "Town", "A stable node where bits rest."};
}

