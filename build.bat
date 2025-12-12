@echo off
echo Building Archive Quest...

if not exist build mkdir build

g++ -std=c++17 -O2 -o build\ArchiveQuest.exe ^
    src\main.cpp ^
    src\game\Game.cpp ^
    src\game\Character.cpp ^
    src\game\Enemy.cpp ^
    src\game\Inventory.cpp ^
    src\game\Combat.cpp ^
    src\game\World.cpp ^
    src\compression\BitIO.cpp ^
    src\compression\Huffman.cpp ^
    src\persistence\SaveManager.cpp ^
    src\util\Random.cpp ^
    -Isrc

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ArchiveQuest.exe built successfully!
    echo.
    g++ -std=c++17 -O2 -o build\pack_assets.exe ^
        tools\pack_assets.cpp ^
        src\compression\BitIO.cpp ^
        src\compression\Huffman.cpp ^
        -Isrc
    if %ERRORLEVEL% EQU 0 (
        echo pack_assets.exe built successfully!
    )
) else (
    echo Build failed!
    exit /b 1
)

echo.
echo Build complete! Run: build\ArchiveQuest.exe

