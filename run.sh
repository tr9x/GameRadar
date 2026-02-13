#!/bin/bash

# Quick run script - kompiluje (jeśli potrzeba) i uruchamia program

set -e

GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

echo "🎮 Game Deals Viewer - Quick Run"
echo ""

# Sprawdź czy istnieje build
if [ ! -f "build/GameDealsViewer" ]; then
    echo -e "${YELLOW}Program nie został jeszcze skompilowany.${NC}"
    echo "Uruchamiam kompilację..."
    echo ""
    ./build.sh
fi

# Sprawdź czy build jest aktualny
if [ src/main.cpp -nt build/GameDealsViewer ] || \
   [ src/mainwindow.cpp -nt build/GameDealsViewer ] || \
   [ src/apimanager.cpp -nt build/GameDealsViewer ] || \
   [ src/dealcard.cpp -nt build/GameDealsViewer ]; then
    echo -e "${YELLOW}Wykryto zmiany w kodzie. Rekompilacja...${NC}"
    echo ""
    cd build
    make -j$(nproc)
    cd ..
    echo ""
fi

echo -e "${GREEN}Uruchamianie programu...${NC}"
echo ""

# Uruchom z wymuszeniem Wayland jeśli dostępny
export QT_QPA_PLATFORM=wayland
./build/GameDealsViewer

# Jeśli Wayland nie działa, spróbuj X11
if [ $? -ne 0 ]; then
    echo ""
    echo "Wayland niedostępny, próba uruchomienia na X11..."
    export QT_QPA_PLATFORM=xcb
    ./build/GameDealsViewer
fi
