#!/bin/bash

# GameRadar - Skrypt budowania Flatpak
# Dużo prostszy niż AppImage!

set -e

# Kolory
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m'

echo -e "${BLUE}════════════════════════════════════════${NC}"
echo -e "${BLUE}   🎮 GameRadar Flatpak Builder 🎮    ${NC}"
echo -e "${BLUE}════════════════════════════════════════${NC}"
echo ""

# Sprawdź czy jest flatpak-builder
if ! command -v flatpak-builder &> /dev/null; then
    echo -e "${RED}❌ flatpak-builder nie jest zainstalowany!${NC}"
    echo ""
    echo "Instalacja:"
    echo "  Arch:   sudo pacman -S flatpak flatpak-builder"
    echo "  Ubuntu: sudo apt install flatpak flatpak-builder"
    echo "  Fedora: sudo dnf install flatpak flatpak-builder"
    echo ""
    exit 1
fi

echo -e "${GREEN}✓ flatpak-builder jest zainstalowany${NC}"
echo ""

# Sprawdź czy runtime jest zainstalowany
if ! flatpak list | grep -q "org.kde.Platform.*6.6"; then
    echo -e "${YELLOW}⬇️  Instaluję KDE runtime 6.6 (zawiera Qt6)...${NC}"
    flatpak install -y flathub org.kde.Platform//6.6
    flatpak install -y flathub org.kde.Sdk//6.6
fi

echo -e "${GREEN}✓ KDE Runtime z Qt6 zainstalowany${NC}"
echo ""

# Najpierw zbuduj projekt normalnie
if [ ! -f "build/GameDealsViewer" ]; then
    echo -e "${BLUE}🔨 Buduję projekt...${NC}"
    ./build.sh <<< "n"  # Nie buduj AppImage
fi

echo ""
echo -e "${BLUE}📦 Buduję Flatpak...${NC}"
echo ""

# Wyczyść stare buildy
rm -rf flatpak-build flatpak-repo

# Zbuduj Flatpak
flatpak-builder --force-clean --repo=flatpak-repo flatpak-build io.github.gameradar.GameRadar.json

echo ""
echo -e "${GREEN}✓ Flatpak zbudowany!${NC}"
echo ""

# Zainstaluj lokalnie
echo -e "${BLUE}📥 Instaluję lokalnie...${NC}"
echo ""

# Dodaj lokalne repo jeśli nie ma
if ! flatpak remotes | grep -q "gameradar-local"; then
    flatpak remote-add --user --no-gpg-verify gameradar-local flatpak-repo
fi

# Zainstaluj
flatpak install --user -y gameradar-local io.github.gameradar.GameRadar

echo ""
echo -e "${GREEN}════════════════════════════════════════${NC}"
echo -e "${GREEN}   ✅ Flatpak zainstalowany!          ${NC}"
echo -e "${GREEN}════════════════════════════════════════${NC}"
echo ""
echo -e "${YELLOW}Jak uruchomić:${NC}"
echo -e "  flatpak run io.github.gameradar.GameRadar"
echo ""
echo -e "${YELLOW}Lub znajdź w menu aplikacji jako 'GameRadar'${NC}"
echo ""
echo -e "${YELLOW}Jak odinstalować:${NC}"
echo -e "  flatpak uninstall io.github.gameradar.GameRadar"
echo ""
echo -e "${GREEN}✓ Flatpak to dużo lepsze rozwiązanie niż AppImage! 🎉${NC}"
echo ""
