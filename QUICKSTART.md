# Archive Quest - Quick Start Guide

## ✅ Build Complete!

Your one-day MVP is ready to play!

## How to Run

### Main Game
```bash
build\ArchiveQuest.exe
```

### Asset Packer Tool
```bash
build\pack_assets.exe
```

## Game Controls

When you start the game, you'll see:
1. **New Game** - Start a fresh adventure
2. **Load Game** - Continue from a saved game
3. **Quit** - Exit

### In-Game Menu Options:
- **Travel** - Move between regions (Town, Cachewood Forest, Ancient Ruins)
- **Inventory** - View compressed items, add/list items
- **Quests** - See quest objectives (decode compressed messages)
- **Fight** - Enter combat with compression-based mechanics
- **Status** - View character stats and compression efficiency
- **Save** - Save your progress (compressed format)
- **Quit** - Return to main menu

## Key Features Implemented

✅ **Huffman Compression** - Core compression algorithm  
✅ **Compressed Inventory** - Items stored as compressed data  
✅ **Quest Decoding** - Decode compressed text to progress  
✅ **Compression Combat** - Damage scales with compression ratio  
✅ **Save/Load** - Game states saved in compressed format  
✅ **Dynamic Regions** - Travel between different areas  

## Game Mechanics

- **Character Classes**: Decoder, Archivist, Bit Warrior
- **Compression Stats**: 
  - Efficiency (affects damage & rewards)
  - Encoding Speed (turn order in combat)
  - Memory Capacity (inventory limits)
- **Combat**: Turn-based with compression ratio affecting damage
- **Quests**: Must decode compressed messages to unlock objectives

## Troubleshooting

If you get compilation errors:
- Make sure MinGW g++ is in your PATH
- Try: `g++ --version` to verify
- The build script uses C++17 standard

## Next Steps (Optional Enhancements)

- Add more regions and quests
- Implement LZ77 and Hybrid compression
- Add corruption events (bit flips in compressed data)
- Expand combat mechanics
- Add more enemy types

Enjoy exploring the compressed chronicles! 🎮

