#pragma once

#include <cstdint>
#include <stdexcept>
#include <vector>

class BitWriter {
public:
    void writeBit(bool bit);
    void writeBits(uint32_t value, int count);
    void writeVarint(uint32_t value);
    std::vector<uint8_t> take() const { return data_; }

private:
    std::vector<uint8_t> data_{0};
    int bitPos_{0};
};

class BitReader {
public:
    explicit BitReader(const std::vector<uint8_t> &data);
    bool readBit();
    uint32_t readBits(int count);
    uint32_t readVarint();
    bool eof() const;

private:
    const std::vector<uint8_t> &data_;
    size_t byteIdx_{0};
    int bitPos_{0};
};

