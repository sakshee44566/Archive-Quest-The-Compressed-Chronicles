#include "Random.h"

namespace {
std::mt19937 &rng() {
    static std::mt19937 gen{std::random_device{}()};
    return gen;
}
}

int Random::range(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng());
}

bool Random::chance(double probability) {
    std::bernoulli_distribution dist(probability);
    return dist(rng());
}

