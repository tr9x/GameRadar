#!/bin/bash

# Build script dla Game Deals Viewer
# Automatycznie sprawdza zależności i kompiluje program

set -e

echo "==================================="
echo "  Game Deals Viewer - Build Script"
echo "==================================="
echo ""

# Kolory
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Funkcja sprawdzająca zależności
check_dependency() {
    if command -v $1 &> /dev/null; then
        echo -e "${GREEN}✓${NC} $1 jest zainstalowane"
        return 0
    else
        echo -e "${RED}✗${NC} $1 NIE jest zainstalowane"
        return 1
    fi
}

echo "Sprawdzanie zależności..."
echo ""

MISSING_DEPS=0

# Sprawdź kompilator
if ! check_dependency g++; then
    MISSING_DEPS=1
    echo "  Instalacja: sudo apt install g++ build-essential"
fi

# Sprawdź CMake
if ! check_dependency cmake; then
    MISSING_DEPS=1
    echo "  Instalacja: sudo apt install cmake"
fi

# Sprawdź Qt6
if pkg-config --exists Qt6Core 2>/dev/null; then
    echo -e "${GREEN}✓${NC} Qt6 jest zainstalowane"
    QT_VERSION=$(pkg-config --modversion Qt6Core)
    echo "  Wersja: $QT_VERSION"
else
    echo -e "${RED}✗${NC} Qt6 NIE jest zainstalowane"
    MISSING_DEPS=1
    echo "  Instalacja Ubuntu/Debian: sudo apt install qt6-base-dev libqt6widgets6 libqt6network6"
    echo "  Instalacja Fedora: sudo dnf install qt6-qtbase-devel"
    echo "  Instalacja Arch: sudo pacman -S qt6-base"
fi

# Sprawdź libcurl
if pkg-config --exists libcurl 2>/dev/null; then
    echo -e "${GREEN}✓${NC} libcurl jest zainstalowane"
else
    echo -e "${RED}✗${NC} libcurl NIE jest zainstalowane"
    MISSING_DEPS=1
    echo "  Instalacja: sudo apt install libcurl4-openssl-dev"
fi

# Sprawdź Wayland (opcjonalne)
if pkg-config --exists wayland-client 2>/dev/null; then
    echo -e "${GREEN}✓${NC} Wayland jest zainstalowany"
else
    echo -e "${YELLOW}⚠${NC}  Wayland nie jest zainstalowany (program będzie działał na X11)"
fi

echo ""

if [ $MISSING_DEPS -eq 1 ]; then
    echo -e "${RED}Błąd: Brakuje wymaganych zależności!${NC}"
    echo ""
    echo "Zainstaluj wszystkie zależności poleceniem:"
    echo ""
    echo -e "${YELLOW}# Ubuntu/Debian:${NC}"
    echo "sudo apt update"
    echo "sudo apt install -y build-essential cmake qt6-base-dev libqt6widgets6 libqt6network6 libcurl4-openssl-dev"
    echo ""
    echo -e "${YELLOW}# Fedora:${NC}"
    echo "sudo dnf install gcc-c++ cmake qt6-qtbase-devel libcurl-devel"
    echo ""
    echo -e "${YELLOW}# Arch Linux:${NC}"
    echo "sudo pacman -S base-devel cmake qt6-base curl"
    echo ""
    exit 1
fi

echo -e "${GREEN}Wszystkie zależności są spełnione!${NC}"
echo ""

# Utwórz katalog build
echo "Tworzenie katalogu build..."
mkdir -p build
cd build

# Konfiguracja CMake
echo ""
echo "Konfiguracja projektu (CMake)..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Kompilacja
echo ""
echo "Kompilacja programu..."
make -j$(nproc)

echo ""
echo -e "${GREEN}==================================="
echo "  Kompilacja zakończona pomyślnie!"
echo -e "===================================${NC}"
echo ""
echo "Plik wykonywalny: $(pwd)/GameDealsViewer"
echo ""
echo "Aby uruchomić program:"
echo "  ./build/GameDealsViewer"
echo ""
echo "Aby zainstalować w systemie:"
echo "  sudo make install"
echo ""

# Wróć do głównego katalogu
cd ..

# Zapytaj czy zbudować Flatpak
echo "════════════════════════════════════════════"
echo ""
read -p "❓ Czy zbudować również Flatpak? (t/n): " -n 1 -r
echo ""
if [[ $REPLY =~ ^[TtYy]$ ]]; then
    echo ""
    echo "🚀 Uruchamianie build_flatpak.sh..."
    echo ""
    chmod +x build_flatpak.sh
    ./build_flatpak.sh
fi

echo ""
