#pragma once

#include <cstdint>
#include <string>
#include <vector>

class ICompressor {
public:
    virtual ~ICompressor() = default;
    virtual std::vector<uint8_t> compress(const std::vector<uint8_t> &input) = 0;
    virtual std::vector<uint8_t> decompress(const std::vector<uint8_t> &input) = 0;
    virtual std::string name() const = 0;
};

