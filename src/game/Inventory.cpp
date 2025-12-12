#include "Inventory.h"
#include <stdexcept>

Inventory::Inventory() = default;

void Inventory::reset(ICompressor *compressor) {
    compressor_ = compressor;
    items_.clear();
    compressedBlob_.clear();
}

void Inventory::addItem(const std::string &id, int count) {
    if (!compressor_) throw std::runtime_error("Inventory compressor not set");
    items_[id] += count;
    recompress();
}

void Inventory::setLogicalItems(const std::map<std::string, int> &items) {
    items_ = items;
    recompress();
}

const std::map<std::string, int> &Inventory::logicalItems() const {
    return items_;
}

size_t Inventory::logicalCount() const {
    size_t total = 0;
    for (auto &p : items_) total += p.second;
    return total;
}

void Inventory::recompress() {
    std::vector<uint8_t> raw;
    for (auto &p : items_) {
        raw.insert(raw.end(), p.first.begin(), p.first.end());
        raw.push_back('=');
        raw.push_back(static_cast<uint8_t>(p.second));
        raw.push_back(';');
    }
    compressedBlob_ = compressor_->compress(raw);
}

