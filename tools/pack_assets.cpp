#include "../src/compression/Huffman.h"
#include <fstream>
#include <iostream>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define mkdir(path, mode) _mkdir(path)
#endif

int main() {
    std::cout << "Packer stub: compresses sample text into assets/precompressed.\n";
    mkdir("assets", 0755);
    mkdir("assets/precompressed", 0755);
    std::string sample = "Cachewood Forest: Trees hum with compressed whispers.";
    Huffman huf;
    auto compressed = huf.compress(std::vector<uint8_t>(sample.begin(), sample.end()));
    std::ofstream out("assets/precompressed/region_cachewood.bin", std::ios::binary);
    out.write(reinterpret_cast<const char *>(compressed.data()), static_cast<std::streamsize>(compressed.size()));
    std::cout << "Wrote assets/precompressed/region_cachewood.bin (" << compressed.size() << " bytes)\n";
    return 0;
}

