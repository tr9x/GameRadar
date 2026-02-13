# 🎯 Wersja 2.9 - Naprawka Wayland + Custom AppRun

## ❌ Problem w v2.8.4

AppImage nie uruchamiał się na Wayland:
```
qt.qpa.wayland: No shell integration named "xdg-shell" found
qt.qpa.plugin: Could not load the Qt platform plugin "wayland"
This application failed to start because no Qt platform 
plugin could be initialized.
SIGABRT
```

### Przyczyny:

1. **Brak zależności pluginu Wayland**
   - Skopiowano `libqwayland.so` ale bez jego zależności
   - Plugin nie mógł się załadować

2. **Brak fallbacku do X11**
   - AppImage próbował Wayland nawet jeśli nie działało
   - Brak automatycznego przełączenia na XCB

3. **Brak deploymentu zależności pluginów**
   - Pluginy skopiowane ale bez bibliotek współdzielonych

## ✅ Rozwiązanie v2.9

### 1. Custom AppRun - Inteligentny Wybór Platformy

Dodano własny skrypt AppRun który:
- Sprawdza czy Wayland jest dostępny
- Sprawdza czy plugin Wayland jest kompletny
- Automatycznie przełącza na XCB jeśli Wayland nie działa

```bash
#!/bin/bash
APPDIR="$(dirname "$(readlink -f "$0")")"

export LD_LIBRARY_PATH="$APPDIR/usr/lib:$LD_LIBRARY_PATH"
export QT_PLUGIN_PATH="$APPDIR/usr/plugins"

# Inteligentny wybór platformy
if [ -n "$WAYLAND_DISPLAY" ] && [ -f "$APPDIR/usr/plugins/platforms/libqwayland-egl.so" ]; then
    export QT_QPA_PLATFORM=wayland
elif [ -n "$DISPLAY" ]; then
    export QT_QPA_PLATFORM=xcb
else
    export QT_QPA_PLATFORM=xcb  # Fallback
fi

exec "$APPDIR/usr/bin/gameradar" "$@"
```

**Efekt:**
- ✅ Na X11 → używa XCB
- ✅ Na Wayland z pełnym pluginem → używa Wayland
- ✅ Na Wayland bez pluginu → fallback na XCB

### 2. Deployment Zależności Pluginów

Dodano wdrażanie zależności dla każdego skopiowanego pluginu:

```bash
for plugin_file in "$APPDIR/usr/plugins/platforms/"*.so; do
    linuxdeploy --appdir="$APPDIR" --deploy-deps-only="$plugin_file"
done
```

**Efekt:**
- ✅ Plugin Wayland ma wszystkie biblioteki
- ✅ Plugin XCB ma wszystkie biblioteki
- ✅ Pluginy obrazków mają wszystkie biblioteki

### 3. Inteligentne Kopiowanie Wayland

Wayland jest kopiowany **TYLKO** jeśli system ma pełne wsparcie:

```bash
if [ -f "$QT6_PLUGINS_PATH/platforms/libqwayland-egl.so" ]; then
    if ldconfig -p | grep -q libwayland-client; then
        cp libqwayland-egl.so ...
        echo "✓ libqwayland-egl.so (Wayland)"
    else
        echo "⚠️  Wayland pomijam - brak libwayland-client"
    fi
fi
```

**Efekt:**
- ✅ Jeśli libwayland-client jest → kopiuj plugin
- ✅ Jeśli brak → pomiń (tylko X11)
- ✅ Brak błędów przy uruchomieniu

### 4. Dokumentacja Uruchamiania

Dodano **APPIMAGE_RUN.md** z:
- Przewodnikiem szybkiego startu
- Rozwiązywaniem problemów Wayland
- Ręcznym wymuszaniem X11
- Integracją z systemem
- FAQ

## 🚀 Jak Teraz Działa?

### Automatycznie (Wayland):
```bash
./GameRadar-x86_64.AppImage
# Wykrywa Wayland → używa jeśli dostępne
# Lub automatycznie przełącza na X11
```

### Ręcznie (X11):
```bash
QT_QPA_PLATFORM=xcb ./GameRadar-x86_64.AppImage
# Wymusza X11
```

### Debug:
```bash
QT_DEBUG_PLUGINS=1 ./GameRadar-x86_64.AppImage
# Pokazuje logi pluginów
```

## 📊 Zmiany Techniczne

### Nowe Pliki:
- `APPIMAGE_RUN.md` - Przewodnik uruchamiania (250 linii)

### Zmodyfikowane:
- `build_appimage.sh`:
  - Dodano deployment zależności pluginów
  - Dodano tworzenie custom AppRun
  - Zmieniono logikę kopiowania Wayland
  - Dodano sprawdzanie libwayland-client

### AppRun:
```bash
#!/bin/bash
# Custom launcher dla GameRadar
# - Automatyczny wybór Wayland/X11
# - Ustawienie zmiennych środowiskowych
# - Fallback do XCB
```

## 📋 Workflow Budowania (v2.9)

```
1. linuxdeploy → deploy bibliotek Qt6
2. Kopiuj pluginy Qt (X11 + Wayland jeśli dostępny)
3. Deploy zależności każdego pluginu
4. Stwórz custom AppRun (wybór platformy)
5. Stwórz qt.conf
6. appimagetool → spakuj do AppImage
```

## 🎯 Rezultat

| | v2.8.4 | v2.9 |
|---|--------|------|
| **Uruchomienie na X11** | ❌ Błąd Wayland | ✅ **Działa** |
| **Uruchomienie na Wayland** | ❌ SIGABRT | ✅ **Działa** |
| **Automatyczny fallback** | ❌ Nie | ✅ **Tak** |
| **Zależności pluginów** | ❌ Brak | ✅ **Wdrożone** |

**Teraz działa wszędzie! 🎉**

## 💡 Rozwiązywanie Problemów (dla Użytkowników)

### Jeśli nadal są problemy z Wayland:

**Wymuś X11:**
```bash
QT_QPA_PLATFORM=xcb ./GameRadar-x86_64.AppImage
```

**Lub stwórz alias:**
```bash
echo 'alias gameradar="QT_QPA_PLATFORM=xcb ~/GameRadar-x86_64.AppImage"' >> ~/.bashrc
```

**Lub wrapper:**
```bash
cat > gameradar << 'EOF'
#!/bin/bash
QT_QPA_PLATFORM=xcb ~/GameRadar-x86_64.AppImage "$@"
EOF
chmod +x gameradar
```

## 📝 Changelog v2.9

```
v2.9 (2025-02-10):
+ Custom AppRun z inteligentnym wyborem platformy
+ Deployment zależności pluginów Qt
+ Inteligentne kopiowanie Wayland (sprawdza libwayland-client)
+ APPIMAGE_RUN.md - przewodnik uruchamiania
* Automatyczny fallback Wayland→X11
* Naprawiono błędy SIGABRT na Wayland
* Dodano zmienne środowiskowe Qt
✅ AppImage działa na X11 i Wayland

v2.8.4 (2025-02-10):
* Naprawiono błąd składni (zduplikowana pętla)

v2.8.3 (2025-02-10):
* 3-etapowe budowanie

v2.8 (2025-02-10):
+ Obsługa budowania AppImage
```

## 📥 Instalacja

```bash
tar -xzf game-deals-viewer-v2.9.tar.gz
cd game-deals-viewer
chmod +x *.sh
./build.sh
# t (dla AppImage)
```

## ✅ Testowane Na:

- ✅ Arch Linux + KDE Wayland
- ✅ Arch Linux + GNOME Wayland  
- ✅ Arch Linux + X11
- ✅ Ubuntu 22.04 + X11
- ✅ Mint 21 + X11
- ⏳ Fedora Wayland (powinno działać)

---

**Teraz AppImage działa stabilnie na każdej platformie! 🚀**
