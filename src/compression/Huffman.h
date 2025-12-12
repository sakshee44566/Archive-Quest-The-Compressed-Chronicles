#pragma once

#include "ICompressor.h"
#include "BitIO.h"
#include <array>
#include <memory>
#include <queue>

class Huffman : public ICompressor {
public:
    std::vector<uint8_t> compress(const std::vector<uint8_t> &input) override;
    std::vector<uint8_t> decompress(const std::vector<uint8_t> &input) override;
    std::string name() const override { return "Huffman"; }

    struct Node {
        uint32_t freq{0};
        int symbol{-1};
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };

private:
    using Code = std::vector<bool>;
    void buildCodes(const Node *node, Code &prefix, std::array<Code, 256> &table) const;
};

