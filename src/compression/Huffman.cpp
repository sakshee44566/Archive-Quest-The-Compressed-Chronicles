#include "Huffman.h"
#include <algorithm>
#include <stdexcept>

namespace {
struct NodeCmp {
    bool operator()(const std::unique_ptr<Huffman::Node> &a,
                    const std::unique_ptr<Huffman::Node> &b) const {
        return a->freq > b->freq;
    }
};
}

std::vector<uint8_t> Huffman::compress(const std::vector<uint8_t> &input) {
    if (input.empty()) return {};

    std::array<uint32_t, 256> freq{};
    for (auto b : input) freq[b]++;

    std::priority_queue<std::unique_ptr<Node>, std::vector<std::unique_ptr<Node>>, NodeCmp> pq;
    for (int i = 0; i < 256; ++i) {
        if (freq[i] > 0) {
            auto n = std::make_unique<Node>();
            n->freq = freq[i];
            n->symbol = i;
            pq.push(std::move(n));
        }
    }
    if (pq.size() == 1) {
        auto dummy = std::make_unique<Node>();
        dummy->freq = 0;
        pq.push(std::move(dummy));
    }
    while (pq.size() > 1) {
        auto a = std::move(const_cast<std::unique_ptr<Node>&>(pq.top())); pq.pop();
        auto b = std::move(const_cast<std::unique_ptr<Node>&>(pq.top())); pq.pop();
        auto parent = std::make_unique<Node>();
        parent->freq = a->freq + b->freq;
        parent->left = std::move(a);
        parent->right = std::move(b);
        pq.push(std::move(parent));
    }
    auto root = std::move(const_cast<std::unique_ptr<Node>&>(pq.top())); pq.pop();

    std::array<Code, 256> table;
    Code prefix;
    buildCodes(root.get(), prefix, table);

    BitWriter writer;
    // header magic
    writer.writeBits('H', 8);
    writer.writeBits('U', 8);
    writer.writeBits('F', 8);
    writer.writeBits('1', 8);
    writer.writeVarint(static_cast<uint32_t>(input.size()));
    for (int i = 0; i < 256; ++i) {
        writer.writeVarint(freq[i]);
    }
    for (auto b : input) {
        for (bool bit : table[b]) writer.writeBit(bit);
    }
    return writer.take();
}

std::vector<uint8_t> Huffman::decompress(const std::vector<uint8_t> &input) {
    if (input.empty()) return {};
    BitReader reader(input);
    auto magic = reader.readBits(8);
    magic |= reader.readBits(8) << 8;
    magic |= reader.readBits(8) << 16;
    magic |= reader.readBits(8) << 24;
    if (magic != ('H' | ('U' << 8) | ('F' << 16) | ('1' << 24))) {
        throw std::runtime_error("Invalid Huffman stream");
    }
    uint32_t originalSize = reader.readVarint();
    std::array<uint32_t, 256> freq{};
    for (int i = 0; i < 256; ++i) {
        freq[i] = reader.readVarint();
    }
    std::priority_queue<std::unique_ptr<Node>, std::vector<std::unique_ptr<Node>>, NodeCmp> pq;
    for (int i = 0; i < 256; ++i) {
        if (freq[i] > 0) {
            auto n = std::make_unique<Node>();
            n->freq = freq[i];
            n->symbol = i;
            pq.push(std::move(n));
        }
    }
    if (pq.empty()) return {};
    if (pq.size() == 1) {
        auto dummy = std::make_unique<Node>();
        dummy->freq = 0;
        pq.push(std::move(dummy));
    }
    while (pq.size() > 1) {
        auto a = std::move(const_cast<std::unique_ptr<Node>&>(pq.top())); pq.pop();
        auto b = std::move(const_cast<std::unique_ptr<Node>&>(pq.top())); pq.pop();
        auto parent = std::make_unique<Node>();
        parent->freq = a->freq + b->freq;
        parent->left = std::move(a);
        parent->right = std::move(b);
        pq.push(std::move(parent));
    }
    auto root = std::move(const_cast<std::unique_ptr<Node>&>(pq.top())); pq.pop();

    std::vector<uint8_t> output;
    output.reserve(originalSize);
    for (uint32_t i = 0; i < originalSize; ++i) {
        const Node *node = root.get();
        while (node->symbol < 0) {
            bool bit = reader.readBit();
            node = bit ? node->right.get() : node->left.get();
            if (!node) throw std::runtime_error("Corrupted Huffman tree");
        }
        output.push_back(static_cast<uint8_t>(node->symbol));
    }
    return output;
}

void Huffman::buildCodes(const Node *node, Code &prefix, std::array<Code, 256> &table) const {
    if (!node) return;
    if (node->symbol >= 0) {
        if (prefix.empty()) prefix.push_back(false); // ensure at least one bit
        table[node->symbol] = prefix;
        return;
    }
    prefix.push_back(false);
    buildCodes(node->left.get(), prefix, table);
    prefix.back() = true;
    buildCodes(node->right.get(), prefix, table);
    prefix.pop_back();
}

