#pragma once

#include "../compression/ICompressor.h"
#include <map>
#include <string>
#include <vector>

class Inventory {
public:
    Inventory();
    void reset(ICompressor *compressor);
    void addItem(const std::string &id, int count);
    void setLogicalItems(const std::map<std::string, int> &items);
    const std::map<std::string, int> &logicalItems() const;
    size_t logicalCount() const;

private:
    void recompress();
    std::map<std::string, int> items_;
    std::vector<uint8_t> compressedBlob_;
    ICompressor *compressor_{nullptr};
};

