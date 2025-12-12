#include "BitIO.h"

void BitWriter::writeBit(bool bit) {
    if (bit) data_.back() |= (1u << bitPos_);
    bitPos_++;
    if (bitPos_ == 8) {
        data_.push_back(0);
        bitPos_ = 0;
    }
}

void BitWriter::writeBits(uint32_t value, int count) {
    for (int i = 0; i < count; ++i) {
        writeBit((value >> i) & 1u);
    }
}

void BitWriter::writeVarint(uint32_t value) {
    while (value >= 0x80) {
        data_.push_back(static_cast<uint8_t>(value | 0x80));
        value >>= 7;
    }
    data_.push_back(static_cast<uint8_t>(value));
}

BitReader::BitReader(const std::vector<uint8_t> &data) : data_(data) {}

bool BitReader::readBit() {
    if (byteIdx_ >= data_.size()) throw std::runtime_error("BitReader out of data");
    bool bit = (data_[byteIdx_] >> bitPos_) & 1u;
    bitPos_++;
    if (bitPos_ == 8) {
        bitPos_ = 0;
        ++byteIdx_;
    }
    return bit;
}

uint32_t BitReader::readBits(int count) {
    uint32_t v = 0;
    for (int i = 0; i < count; ++i) {
        if (readBit()) v |= (1u << i);
    }
    return v;
}

uint32_t BitReader::readVarint() {
    uint32_t result = 0;
    int shift = 0;
    while (true) {
        if (byteIdx_ >= data_.size()) throw std::runtime_error("Varint truncated");
        uint8_t byte = data_[byteIdx_++];
        result |= static_cast<uint32_t>(byte & 0x7F) << shift;
        if ((byte & 0x80) == 0) break;
        shift += 7;
    }
    return result;
}

bool BitReader::eof() const {
    return byteIdx_ >= data_.size();
}

