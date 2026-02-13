# 🔧 Wersja 2.8.3 - Naprawka Kolejności Deploymentu

## ❌ Problem w v2.8.2

Błąd podczas budowania:
```
ERROR: No such file or directory: GameRadar.AppDir/usr/plugins/imageformats/libqpng.so
```

**Przyczyna:**  
Kopiowaliśmy pluginy Qt PRZED uruchomieniem linuxdeploy, ale parametr `--output appimage` próbował od razu spakować, a pluginy jeszcze nie miały wdrożonych zależności.

## ✅ Rozwiązanie v2.8.3

### Zmieniona Kolejność (3 Etapy):

**Etap 1: Deployment Bibliotek**
```bash
linuxdeploy \
    --appdir=GameRadar.AppDir \
    --executable=.../gameradar
# (BEZ --output appimage)
```
Wdraża podstawowe biblioteki Qt6.

**Etap 2: Dodanie Pluginów Qt**
```bash
# Ręcznie kopiujemy tylko potrzebne
cp libqxcb.so -> AppDir/usr/plugins/platforms/
cp libqjpeg.so -> AppDir/usr/plugins/imageformats/
# itd.

# Tworzymy qt.conf
cat > qt.conf
```

**Etap 3: Pakowanie**
```bash
appimagetool GameRadar.AppDir GameRadar-x86_64.AppImage
```
Pakuje gotowy AppDir do AppImage.

## 📊 Przed vs Po

### v2.8.2 (ZŁA kolejność):
```
1. Kopiuj pluginy Qt ❌ (za wcześnie)
2. linuxdeploy --output appimage ❌ (błąd - pluginy bez zależności)
```

### v2.8.3 (DOBRA kolejność):
```
1. linuxdeploy (deployment) ✅
2. Kopiuj pluginy Qt ✅
3. appimagetool (pakowanie) ✅
```

## 🆕 Nowe Narzędzie

Dodano **appimagetool** do pakowania:
```bash
appimagetool-x86_64.AppImage
```
Automatycznie pobierany jeśli nie ma.

## 🔨 Co Zostało Zmienione?

### build_appimage.sh - Struktura:

```bash
# ETAP 1/3: Deployment bibliotek
linuxdeploy \
    --appdir="$APPDIR" \
    --executable="$APPDIR/usr/bin/gameradar"
    # (bez --output appimage)

# ETAP 2/3: Kopiowanie pluginów Qt6
mkdir -p "$APPDIR/usr/plugins/..."
cp pluginy...
cat > qt.conf

# ETAP 3/3: Pakowanie do AppImage
appimagetool "$APPDIR" "$OUTPUT"
```

### Usunięto:
- `linuxdeploy-plugin-qt` (nie używamy)
- `--output appimage` w pierwszym wywołaniu linuxdeploy

### Dodano:
- `appimagetool` do pakowania
- 3-etapową strukturę budowania
- Komunikaty "Etap X/3"

## 🚀 Teraz Działa!

```bash
./build.sh
# t (dla AppImage)

🔨 Etap 1/3: Deployment bibliotek...
[linuxdeploy wdraża Qt6...]
✓ Biblioteki wdrożone

📦 Etap 2/3: Kopiowanie pluginów Qt6...
  ✓ libqxcb.so (X11)
  ✓ libqjpeg.so
  ✓ libqpng.so
✓ Pluginy skopiowane
✓ Utworzono qt.conf

🔨 Etap 3/3: Pakowanie do AppImage...
[appimagetool pakuje...]

✅ AppImage zbudowany pomyślnie!
```

**Czysto i działa! ✨**

## 📝 Changelog v2.8.3

```
v2.8.3 (2025-02-10):
* Zmieniono kolejność budowania (3 etapy)
* Dodano appimagetool do pakowania
* Naprawiono błąd "No such file or directory"
* Usunięto --output appimage z pierwszego linuxdeploy
* Dodano komunikaty "Etap X/3"
+ AppImage buduje się poprawnie

v2.8.2 (2025-02-10):
* Usunięto linuxdeploy-plugin-qt
* Ręczny deployment pluginów
* Naprawiono błąd heif

v2.8.1 (2025-02-10):
* Dodano NO_STRIP=1

v2.8 (2025-02-10):
+ Obsługa budowania AppImage
```

## 📥 Instalacja

```bash
tar -xzf game-deals-viewer-v2.8.3.tar.gz
cd game-deals-viewer
chmod +x *.sh
./build.sh
# t
```

**Teraz AppImage buduje się bez błędów kolejności! 🎉**
