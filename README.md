# Archive Quest: The Compressed Chronicles

A text-based RPG where compression algorithms are core to gameplay mechanics. Players explore a digital realm where data corruption is part of the narrative, using compression skills to restore order.

## Quick Start

### Build (Windows with MinGW)

Simply run:
```bash
build.bat
```

This will compile both executables:
- `build\ArchiveQuest.exe` - The main game
- `build\pack_assets.exe` - Asset packing tool

### Run

```bash
build\ArchiveQuest.exe
```

## Features

- **Huffman Compression**: Core compression algorithm used throughout the game
- **Compressed Inventory**: Items stored as compressed data structures
- **Quest Decoding**: Players must decode compressed text to progress
- **Compression-Based Combat**: Damage scales with compression efficiency
- **Save/Load**: Game states saved in compressed format
- **Dynamic World Loading**: Regions loaded from compressed files

## Project Structure

```
ArchiveQuest/
├── src/
│   ├── main.cpp              # Entry point
│   ├── game/                 # RPG core systems
│   ├── compression/          # Compression algorithms
│   ├── persistence/          # Save/load system
│   └── util/                 # Utilities
├── tools/
│   └── pack_assets.cpp       # Asset packing tool
└── build.bat                 # Build script
```

## Game Mechanics

- **Character Classes**: Decoder, Archivist, Bit Warrior
- **Compression Stats**: Efficiency, Encoding Speed, Memory Capacity
- **Combat**: Turn-based with compression ratio affecting damage
- **Quests**: Decode compressed messages to unlock objectives
- **World**: Travel between regions loaded from compressed files

## Building from Source

### Requirements
- C++17 compatible compiler (MinGW g++, MSVC, or Clang)
- Windows (or adapt build script for Linux/Mac)

### Manual Build (if build.bat doesn't work)

```bash
g++ -std=c++17 -O2 -o ArchiveQuest.exe src/main.cpp src/game/*.cpp src/compression/*.cpp src/persistence/*.cpp src/util/*.cpp -Isrc
```

## License

Educational project - feel free to use and modify!

