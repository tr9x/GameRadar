#!/bin/bash

# GameRadar - Skrypt budowania AppImage
# Tworzy przenośny plik .AppImage działający na każdej dystrybucji Linux

set -e

# Kolory
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}════════════════════════════════════════${NC}"
echo -e "${BLUE}   🎮 GameRadar AppImage Builder 🎮   ${NC}"
echo -e "${BLUE}════════════════════════════════════════${NC}"
echo ""

# Sprawdź czy zbudowano projekt
if [ ! -f "build/GameDealsViewer" ]; then
    echo -e "${RED}❌ Błąd: Nie znaleziono build/GameDealsViewer${NC}"
    echo ""
    echo "Najpierw skompiluj projekt:"
    echo "  ./build.sh"
    echo ""
    exit 1
fi

echo -e "${GREEN}✓ Znaleziono plik wykonywalny${NC}"
echo ""

# Sprawdź linuxdeploy
LINUXDEPLOY="linuxdeploy-x86_64.AppImage"

if [ ! -f "$LINUXDEPLOY" ]; then
    echo -e "${YELLOW}⬇️  Pobieranie linuxdeploy...${NC}"
    wget -q --show-progress "https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/linuxdeploy-x86_64.AppImage"
    chmod +x "$LINUXDEPLOY"
fi

# Nie pobieramy linuxdeploy-plugin-qt - robimy deployment Qt ręcznie

echo ""
echo -e "${GREEN}✓ Narzędzia gotowe${NC}"
echo ""

# Stwórz katalog AppDir
APPDIR="GameRadar.AppDir"
rm -rf "$APPDIR"
mkdir -p "$APPDIR/usr/bin"
mkdir -p "$APPDIR/usr/share/applications"
mkdir -p "$APPDIR/usr/share/icons/hicolor/256x256/apps"

echo -e "${BLUE}📦 Przygotowywanie struktury AppDir...${NC}"

# Kopiuj plik wykonywalny
cp build/GameDealsViewer "$APPDIR/usr/bin/gameradar"
chmod +x "$APPDIR/usr/bin/gameradar"

# Stwórz plik .desktop
cat > "$APPDIR/usr/share/applications/gameradar.desktop" << 'EOF'
[Desktop Entry]
Type=Application
Name=GameRadar
Comment=Steam, Epic Games & GOG Deals Viewer
Exec=gameradar
Icon=gameradar
Categories=Game;
Terminal=false
EOF

# Stwórz prostą ikonę (SVG)
cat > "$APPDIR/usr/share/icons/hicolor/256x256/apps/gameradar.svg" << 'EOF'
<?xml version="1.0" encoding="UTF-8"?>
<svg width="256" height="256" xmlns="http://www.w3.org/2000/svg">
  <rect width="256" height="256" rx="30" fill="#1a1a2e"/>
  <circle cx="128" cy="100" r="60" fill="#0f3460"/>
  <circle cx="128" cy="100" r="40" fill="#e94560"/>
  <text x="128" y="200" font-family="Arial" font-size="48" font-weight="bold" fill="#00ff00" text-anchor="middle">GR</text>
</svg>
EOF

# Skopiuj ikonę do głównego katalogu AppDir
cp "$APPDIR/usr/share/icons/hicolor/256x256/apps/gameradar.svg" "$APPDIR/gameradar.svg"
cp "$APPDIR/usr/share/applications/gameradar.desktop" "$APPDIR/gameradar.desktop"

echo -e "${GREEN}✓ Struktura AppDir gotowa${NC}"
echo ""

# Wykryj Qt6
echo -e "${BLUE}🔍 Wykrywanie Qt6...${NC}"

# Ścieżka do bibliotek Qt6
QT6_LIB_PATH=""
if [ -d "/usr/lib/x86_64-linux-gnu/qt6" ]; then
    QT6_LIB_PATH="/usr/lib/x86_64-linux-gnu/qt6"
elif [ -d "/usr/lib/qt6" ]; then
    QT6_LIB_PATH="/usr/lib/qt6"
elif [ -d "/usr/lib" ] && [ -f "/usr/lib/libQt6Core.so.6" ]; then
    QT6_LIB_PATH="/usr/lib"
elif command -v qmake6 &> /dev/null; then
    QT6_LIB_PATH=$(qmake6 -query QT_INSTALL_LIBS)
fi

# Ścieżka do pluginów Qt6
QT6_PLUGINS_PATH=""
if [ -d "/usr/lib/qt6/plugins" ]; then
    QT6_PLUGINS_PATH="/usr/lib/qt6/plugins"
elif [ -d "/usr/lib/x86_64-linux-gnu/qt6/plugins" ]; then
    QT6_PLUGINS_PATH="/usr/lib/x86_64-linux-gnu/qt6/plugins"
elif command -v qmake6 &> /dev/null; then
    QT6_PLUGINS_PATH=$(qmake6 -query QT_INSTALL_PLUGINS)
fi

if [ -z "$QT6_LIB_PATH" ] || [ -z "$QT6_PLUGINS_PATH" ]; then
    echo -e "${RED}❌ Nie znaleziono Qt6!${NC}"
    echo ""
    echo "Zainstaluj Qt6:"
    echo "  Arch: sudo pacman -S qt6-base"
    echo "  Ubuntu/Mint: sudo apt install qt6-base-dev"
    echo ""
    exit 1
fi

echo -e "${GREEN}✓ Znaleziono Qt6 libs: $QT6_LIB_PATH${NC}"
echo -e "${GREEN}✓ Znaleziono Qt6 plugins: $QT6_PLUGINS_PATH${NC}"
echo ""

# Buduj AppImage (etap 1 - deployment bibliotek)
echo -e "${BLUE}🔨 Etap 1/3: Deployment bibliotek...${NC}"
echo ""

OUTPUT="GameRadar-x86_64.AppImage"

# Usuń stary AppImage jeśli istnieje
rm -f "$OUTPUT"

# Wyłącz strip - na Arch z nowszymi bibliotekami może powodować ostrzeżenia
export NO_STRIP=1

# Uruchom linuxdeploy dla deploymentu podstawowych bibliotek (BEZ pakowania do AppImage)
./"$LINUXDEPLOY" \
    --appdir="$APPDIR" \
    --executable="$APPDIR/usr/bin/gameradar" \
    --desktop-file="$APPDIR/gameradar.desktop" \
    --icon-file="$APPDIR/gameradar.svg"

echo ""
echo -e "${GREEN}✓ Biblioteki wdrożone${NC}"
echo ""

# Etap 2: Ręcznie dodaj pluginy Qt (unikamy problematycznych heif/hdr)
echo -e "${BLUE}📦 Etap 2/3: Kopiowanie pluginów Qt6...${NC}"
mkdir -p "$APPDIR/usr/plugins/platforms"
mkdir -p "$APPDIR/usr/plugins/imageformats"
mkdir -p "$APPDIR/usr/plugins/wayland-shell-integration"
mkdir -p "$APPDIR/usr/plugins/wayland-decoration-client"

echo "  Używam pluginów z: $QT6_PLUGINS_PATH"

# Platforms (X11 i Wayland)
if [ -f "$QT6_PLUGINS_PATH/platforms/libqxcb.so" ]; then
    cp "$QT6_PLUGINS_PATH/platforms/libqxcb.so" "$APPDIR/usr/plugins/platforms/"
    echo "  ✓ libqxcb.so (X11)"
else
    echo -e "  ${RED}✗ libqxcb.so nie znaleziono - WYMAGANY!${NC}"
    exit 1
fi

# Wayland - kopiuj tylko jeśli mamy wszystkie wymagane biblioteki
if [ -f "$QT6_PLUGINS_PATH/platforms/libqwayland-egl.so" ]; then
    # Sprawdź czy libwayland-client jest dostępny
    if ldconfig -p | grep -q libwayland-client; then
        cp "$QT6_PLUGINS_PATH/platforms/libqwayland-egl.so" "$APPDIR/usr/plugins/platforms/" 2>/dev/null
        echo "  ✓ libqwayland-egl.so (Wayland)"
    else
        echo "  ⚠️  Wayland pomijam - brak libwayland-client"
    fi
else
    echo "  ℹ️  Wayland niedostępny (tylko X11)"
fi

# Wayland shell integrations (wymagane przez Wayland)
mkdir -p "$APPDIR/usr/plugins/wayland-shell-integration"
for shell in xdg-shell wl-shell ivi-shell qt-shell; do
    if [ -f "$QT6_PLUGINS_PATH/wayland-shell-integration/lib${shell}.so" ]; then
        cp "$QT6_PLUGINS_PATH/wayland-shell-integration/lib${shell}.so" "$APPDIR/usr/plugins/wayland-shell-integration/"
        echo "  ✓ lib${shell}.so (Wayland shell)"
    fi
done

# Wayland decoration plugins (opcjonalne ale przydatne)
if [ -d "$QT6_PLUGINS_PATH/wayland-decoration-client" ]; then
    mkdir -p "$APPDIR/usr/plugins/wayland-decoration-client"
    for decoration in "$QT6_PLUGINS_PATH/wayland-decoration-client"/*.so; do
        if [ -f "$decoration" ]; then
            cp "$decoration" "$APPDIR/usr/plugins/wayland-decoration-client/"
            echo "  ✓ $(basename $decoration) (Wayland decoration)"
        fi
    done
fi

# Wayland graphics integration
if [ -d "$QT6_PLUGINS_PATH/wayland-graphics-integration-client" ]; then
    mkdir -p "$APPDIR/usr/plugins/wayland-graphics-integration-client"
    for gfx in "$QT6_PLUGINS_PATH/wayland-graphics-integration-client"/*.so; do
        if [ -f "$gfx" ]; then
            cp "$gfx" "$APPDIR/usr/plugins/wayland-graphics-integration-client/"
            echo "  ✓ $(basename $gfx) (Wayland gfx)"
        fi
    done
fi

# Wayland Shell Integration (KRYTYCZNE dla Wayland!)
if [ -d "$QT6_PLUGINS_PATH/wayland-shell-integration" ]; then
    for shell_plugin in "$QT6_PLUGINS_PATH/wayland-shell-integration"/*.so; do
        if [ -f "$shell_plugin" ]; then
            cp "$shell_plugin" "$APPDIR/usr/plugins/wayland-shell-integration/"
            echo "  ✓ $(basename $shell_plugin) (Wayland shell)"
        fi
    done
fi

# Wayland Decoration (opcjonalne, ale polecane)
if [ -d "$QT6_PLUGINS_PATH/wayland-decoration-client" ]; then
    for deco_plugin in "$QT6_PLUGINS_PATH/wayland-decoration-client"/*.so; do
        if [ -f "$deco_plugin" ]; then
            cp "$deco_plugin" "$APPDIR/usr/plugins/wayland-decoration-client/"
            echo "  ✓ $(basename $deco_plugin) (Wayland decoration)"
        fi
    done
fi

# Image formats (tylko podstawowe - bez heif/hdr które powodują problemy)
for plugin in libqjpeg.so libqpng.so libqsvg.so libqgif.so libqico.so; do
    if [ -f "$QT6_PLUGINS_PATH/imageformats/$plugin" ]; then
        cp "$QT6_PLUGINS_PATH/imageformats/$plugin" "$APPDIR/usr/plugins/imageformats/"
        echo "  ✓ $plugin"
    else
        echo "  ⚠️  $plugin nie znaleziono (pominięto)"
    fi
done

echo ""
echo -e "${GREEN}✓ Pluginy skopiowane${NC}"
echo ""

# Deploy zależności dla pluginów Qt
echo -e "${BLUE}📦 Wdrażanie zależności pluginów...${NC}"

# Deploy zależności dla każdego skopiowanego pluginu
for plugin_file in "$APPDIR/usr/plugins/platforms/"*.so "$APPDIR/usr/plugins/imageformats/"*.so; do
    if [ -f "$plugin_file" ]; then
        echo "  Wdrażam zależności: $(basename $plugin_file)"
        ./"$LINUXDEPLOY" \
            --appdir="$APPDIR" \
            --deploy-deps-only="$plugin_file" 2>&1 | grep -v "WARNING" || true
    fi
done

echo ""
echo -e "${GREEN}✓ Zależności pluginów wdrożone${NC}"
echo ""

# Stwórz qt.conf aby Qt wiedział gdzie są pluginy
cat > "$APPDIR/usr/bin/qt.conf" << 'EOF'
[Paths]
Prefix = ../
Plugins = plugins
EOF

echo -e "${GREEN}✓ Utworzono qt.conf${NC}"
echo ""

# Stwórz własny AppRun który ustawi zmienne środowiskowe
cat > "$APPDIR/AppRun" << 'APPRUNEOF'
#!/bin/bash

# AppRun dla GameRadar
# Ustawia zmienne środowiskowe i uruchamia aplikację

APPDIR="$(dirname "$(readlink -f "$0")")"

# Dodaj nasze ścieżki do bibliotek
export LD_LIBRARY_PATH="$APPDIR/usr/lib:$LD_LIBRARY_PATH"

# Ustaw ścieżkę do pluginów Qt
export QT_PLUGIN_PATH="$APPDIR/usr/plugins"

# WAŻNE: Wymuś użycie X11 (XCB) zamiast Wayland
# Wayland ma problemy z integracją shell w AppImage
export QT_QPA_PLATFORM=xcb

# Jeśli X11 nie działa, spróbuj Wayland
if [ -z "$DISPLAY" ] && [ -n "$WAYLAND_DISPLAY" ]; then
    export QT_QPA_PLATFORM=wayland
fi

# Uruchom aplikację
exec "$APPDIR/usr/bin/gameradar" "$@"
APPRUNEOF

chmod +x "$APPDIR/AppRun"

echo -e "${GREEN}✓ Utworzono AppRun${NC}"
echo ""

# Wdróż zależności pluginów Qt
echo -e "${BLUE}📦 Wdrażanie zależności pluginów...${NC}"

# Lista pluginów do wdrożenia zależności
PLUGINS_TO_DEPLOY=""
if [ -f "$APPDIR/usr/plugins/platforms/libqxcb.so" ]; then
    PLUGINS_TO_DEPLOY="$PLUGINS_TO_DEPLOY $APPDIR/usr/plugins/platforms/libqxcb.so"
fi
if [ -f "$APPDIR/usr/plugins/platforms/libqwayland.so" ]; then
    PLUGINS_TO_DEPLOY="$PLUGINS_TO_DEPLOY $APPDIR/usr/plugins/platforms/libqwayland.so"
fi

# Wdróż zależności dla każdego pluginu
for plugin in $PLUGINS_TO_DEPLOY; do
    echo "  Wdrażam zależności: $(basename $plugin)"
    ./"$LINUXDEPLOY" --appdir="$APPDIR" --deploy-deps-only="$plugin" 2>&1 | grep -v "WARNING:" || true
done

echo -e "${GREEN}✓ Zależności pluginów wdrożone${NC}"
echo ""

# Stwórz custom AppRun z fallbackiem X11 jeśli Wayland nie działa
echo -e "${BLUE}📝 Tworzenie AppRun z fallbackiem...${NC}"
cat > "$APPDIR/AppRun" << 'APPRUNEOF'
#!/bin/bash
# Custom AppRun dla GameRadar z fallbackiem Wayland -> X11

# Znajdź katalog główny AppImage
HERE="$(dirname "$(readlink -f "${0}")")"

# Znajdź plik wykonywalny (może być w różnych lokalizacjach)
EXEC=""
if [ -f "${HERE}/usr/bin/gameradar" ]; then
    EXEC="${HERE}/usr/bin/gameradar"
elif [ -f "${HERE}/bin/gameradar" ]; then
    EXEC="${HERE}/bin/gameradar"
elif [ -f "${HERE}/gameradar" ]; then
    EXEC="${HERE}/gameradar"
else
    echo "BŁĄD: Nie znaleziono pliku wykonywalnego gameradar" >&2
    echo "Szukano w:" >&2
    echo "  ${HERE}/usr/bin/gameradar" >&2
    echo "  ${HERE}/bin/gameradar" >&2
    echo "  ${HERE}/gameradar" >&2
    exit 1
fi

echo "Używam: $EXEC" >&2

# Ustaw LD_LIBRARY_PATH
export LD_LIBRARY_PATH="${HERE}/usr/lib:${HERE}/lib:${LD_LIBRARY_PATH}"

# Ustaw Qt plugins path
export QT_PLUGIN_PATH="${HERE}/usr/plugins:${HERE}/plugins:${QT_PLUGIN_PATH}"

# Próbuj Wayland jeśli dostępny
if [ -n "$WAYLAND_DISPLAY" ]; then
    export QT_QPA_PLATFORM=wayland
    
    # Uruchom aplikację na Wayland
    "$EXEC" "$@" 2>/dev/null
    EXIT_CODE=$?
    
    # Jeśli Wayland nie zadziałał (błąd shell integration), spróbuj X11
    if [ $EXIT_CODE -ne 0 ]; then
        echo "Wayland nie zadziałał, przełączam na X11..." >&2
        export QT_QPA_PLATFORM=xcb
        exec "$EXEC" "$@"
    fi
    
    exit $EXIT_CODE
else
    # Brak Wayland, użyj X11
    export QT_QPA_PLATFORM=xcb
    exec "$EXEC" "$@"
fi
APPRUNEOF

chmod +x "$APPDIR/AppRun"
echo -e "${GREEN}✓ Utworzono AppRun z automatycznym fallbackiem X11${NC}"
echo ""

# Debug - pokaż strukturę AppDir
echo -e "${BLUE}📂 Struktura AppDir:${NC}"
echo "AppRun: $(file $APPDIR/AppRun)"
echo "gameradar: $(file $APPDIR/usr/bin/gameradar 2>&1)"
echo ""
echo "Zawartość AppDir:"
ls -la "$APPDIR/" | head -10
echo ""
echo "Zawartość usr/bin:"
ls -la "$APPDIR/usr/bin/" | head -5
echo ""

# Etap 3: Spakuj do AppImage
echo -e "${BLUE}🔨 Etap 3/3: Pakowanie do AppImage...${NC}"
echo ""

OUTPUT="GameRadar-x86_64.AppImage"
rm -f "$OUTPUT"

# Pobierz appimagetool jeśli nie ma
APPIMAGETOOL="appimagetool-x86_64.AppImage"
if [ ! -f "$APPIMAGETOOL" ]; then
    echo -e "${YELLOW}⬇️  Pobieranie appimagetool...${NC}"
    wget -q --show-progress "https://github.com/AppImage/AppImageKit/releases/download/continuous/appimagetool-x86_64.AppImage"
    chmod +x "$APPIMAGETOOL"
fi

# Spakuj AppDir do AppImage - PROSTO i PROSTO!
echo "Pakuję używając appimagetool..."
ARCH=x86_64 ./"$APPIMAGETOOL" "$APPDIR" "$OUTPUT" 2>&1 | grep -v "AppImageHub\|pull request" || true

# Sprawdź czy pakowanie się powiodło
if [ ! -f "$OUTPUT" ]; then
    echo -e "${RED}❌ Nie udało się stworzyć AppImage${NC}"
    exit 1
fi

echo ""

# Sprawdź czy powstał AppImage
if [ -f "$OUTPUT" ]; then
    # Przenieś do katalogu głównego
    mv "$OUTPUT" ./
    
    # Nadaj uprawnienia
    chmod +x "$OUTPUT"
    
    # Pokaż rozmiar
    SIZE=$(du -h "$OUTPUT" | cut -f1)
    
    echo ""
    echo -e "${GREEN}════════════════════════════════════════${NC}"
    echo -e "${GREEN}   ✅ AppImage zbudowany pomyślnie!   ${NC}"
    echo -e "${GREEN}════════════════════════════════════════${NC}"
    echo ""
    echo -e "📦 Plik: ${BLUE}$OUTPUT${NC}"
    echo -e "📏 Rozmiar: ${YELLOW}$SIZE${NC}"
    echo ""
    echo -e "${YELLOW}Jak uruchomić:${NC}"
    echo -e "  ./$OUTPUT"
    echo ""
    echo -e "${YELLOW}Lub skopiuj na inny komputer i uruchom:${NC}"
    echo -e "  chmod +x $OUTPUT"
    echo -e "  ./$OUTPUT"
    echo ""
    echo -e "${GREEN}✓ AppImage działa na każdej dystrybucji Linux!${NC}"
    echo -e "${GREEN}✓ Nie wymaga instalacji zależności!${NC}"
    echo -e "${GREEN}✓ Przenieś plik gdzie chcesz i uruchom!${NC}"
    echo ""
else
    echo -e "${RED}❌ Błąd: Nie udało się zbudować AppImage${NC}"
    echo ""
    echo "Sprawdź logi powyżej dla szczegółów."
    echo ""
    exit 1
fi

# Czyszczenie (opcjonalne)
read -p "Czy usunąć katalog tymczasowy AppDir? (t/n): " -n 1 -r
echo ""
if [[ $REPLY =~ ^[TtYy]$ ]]; then
    rm -rf "$APPDIR"
    echo -e "${GREEN}✓ Wyczyszczono katalog tymczasowy${NC}"
fi

echo ""
echo -e "${BLUE}════════════════════════════════════════${NC}"
echo -e "${BLUE}          Gotowe! 🎉                   ${NC}"
echo -e "${BLUE}════════════════════════════════════════${NC}"
echo ""
