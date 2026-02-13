#!/bin/bash

# GameRadar - Uniwersalny skrypt uruchomieniowy
# Działa na Arch, Ubuntu, Mint, Debian, Fedora

EXECUTABLE="./build/GameDealsViewer"

# Kolory
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo "🎮 GameRadar - Uruchamianie..."
echo ""

# Sprawdź czy plik wykonywalny istnieje
if [ ! -f "$EXECUTABLE" ]; then
    echo -e "${RED}❌ Błąd: Plik $EXECUTABLE nie istnieje!${NC}"
    echo ""
    echo "Musisz najpierw skompilować program:"
    echo "  ./build.sh"
    echo ""
    exit 1
fi

# Sprawdź czy plik jest wykonywalny
if [ ! -x "$EXECUTABLE" ]; then
    echo -e "${YELLOW}⚠️  Nadawanie uprawnień do wykonania...${NC}"
    chmod +x "$EXECUTABLE"
fi

# Wykryj dystrybucję
if [ -f /etc/os-release ]; then
    . /etc/os-release
    DISTRO=$ID
    DISTRO_NAME=$NAME
else
    DISTRO="unknown"
    DISTRO_NAME="Unknown Linux"
fi

echo -e "${GREEN}✓ Wykryto: $DISTRO_NAME${NC}"
echo ""

# Sprawdź zależności Qt6
echo "Sprawdzanie zależności Qt6..."

MISSING_LIBS=()

# Sprawdź Qt6 Core
if ! ldconfig -p | grep -q libQt6Core; then
    MISSING_LIBS+=("Qt6Core")
fi

# Sprawdź Qt6 Widgets
if ! ldconfig -p | grep -q libQt6Widgets; then
    MISSING_LIBS+=("Qt6Widgets")
fi

# Sprawdź Qt6 Network
if ! ldconfig -p | grep -q libQt6Network; then
    MISSING_LIBS+=("Qt6Network")
fi

# Jeśli brakuje bibliotek
if [ ${#MISSING_LIBS[@]} -gt 0 ]; then
    echo -e "${RED}❌ Brakujące biblioteki:${NC}"
    for lib in "${MISSING_LIBS[@]}"; do
        echo "   - $lib"
    done
    echo ""
    echo -e "${YELLOW}Instalacja zależności dla $DISTRO_NAME:${NC}"
    echo ""
    
    case "$DISTRO" in
        arch|manjaro)
            echo "  sudo pacman -S qt6-base qt6-networkauth"
            ;;
        ubuntu|debian|linuxmint|pop)
            echo "  sudo apt update"
            echo "  sudo apt install qt6-base-dev libqt6network6"
            ;;
        fedora)
            echo "  sudo dnf install qt6-qtbase qt6-qtbase-gui"
            ;;
        opensuse*)
            echo "  sudo zypper install qt6-base qt6-network"
            ;;
        *)
            echo "  Zainstaluj pakiety Qt6 dla swojej dystrybucji"
            ;;
    esac
    echo ""
    exit 1
fi

echo -e "${GREEN}✓ Wszystkie zależności Qt6 zainstalowane${NC}"
echo ""

# Ustaw LD_LIBRARY_PATH jeśli Qt6 jest w niestandardowej lokalizacji
if [ -d "/usr/lib/x86_64-linux-gnu/qt6" ]; then
    export LD_LIBRARY_PATH="/usr/lib/x86_64-linux-gnu/qt6:$LD_LIBRARY_PATH"
fi

# Uruchom program
echo "🚀 Uruchamianie GameRadar..."
echo ""

# Wykryj środowisko graficzne
if [ -n "$WAYLAND_DISPLAY" ]; then
    echo "Środowisko: Wayland"
    export QT_QPA_PLATFORM=wayland
elif [ -n "$DISPLAY" ]; then
    echo "Środowisko: X11"
    export QT_QPA_PLATFORM=xcb
fi

echo ""

# Uruchom
"$EXECUTABLE" "$@"

EXIT_CODE=$?

if [ $EXIT_CODE -ne 0 ]; then
    echo ""
    echo -e "${RED}❌ Program zakończył się błędem (kod: $EXIT_CODE)${NC}"
    echo ""
    echo "Sprawdź logi powyżej dla szczegółów."
    echo ""
    echo "Jeśli widzisz błędy bibliotek Qt6, zainstaluj brakujące pakiety."
    echo ""
fi

exit $EXIT_CODE
