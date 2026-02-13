#!/bin/bash

# Skrypt instalujący program w systemie

set -e

GREEN='\033[0;32m'
YELLOW='\033[1;33m'
RED='\033[0;31m'
NC='\033[0m'

echo "=================================="
echo "  Game Deals Viewer - Instalacja"
echo "=================================="
echo ""

# Sprawdź czy program jest skompilowany
if [ ! -f "build/GameDealsViewer" ]; then
    echo -e "${RED}Błąd: Program nie jest skompilowany!${NC}"
    echo "Najpierw uruchom: ./build.sh"
    exit 1
fi

echo "Instalacja programu w systemie..."
echo ""

# Instalacja binarium
echo "1. Kopiowanie pliku wykonywalnego..."
sudo install -Dm755 build/GameDealsViewer /usr/local/bin/GameDealsViewer
echo -e "${GREEN}✓${NC} Zainstalowano w /usr/local/bin/GameDealsViewer"

# Instalacja .desktop
echo ""
echo "2. Instalacja skrótu aplikacji..."
sudo install -Dm644 GameDealsViewer.desktop /usr/share/applications/GameDealsViewer.desktop
echo -e "${GREEN}✓${NC} Zainstalowano w /usr/share/applications/"

# Aktualizacja bazy danych aplikacji
echo ""
echo "3. Aktualizacja bazy danych aplikacji..."
if command -v update-desktop-database &> /dev/null; then
    sudo update-desktop-database /usr/share/applications/
    echo -e "${GREEN}✓${NC} Zaktualizowano bazę danych"
fi

echo ""
echo -e "${GREEN}=================================="
echo "  Instalacja zakończona pomyślnie!"
echo -e "==================================${NC}"
echo ""
echo "Program możesz teraz uruchomić:"
echo "  • Z terminala: GameDealsViewer"
echo "  • Z menu aplikacji: szukaj 'Game Deals Viewer'"
echo ""
echo "Aby odinstalować:"
echo "  sudo rm /usr/local/bin/GameDealsViewer"
echo "  sudo rm /usr/share/applications/GameDealsViewer.desktop"
echo ""
