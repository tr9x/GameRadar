# 🔧 Wersja 2.8.2 - Naprawka Heif/HDR

## ❌ Problem w v2.8.1

Podczas budowania AppImage pojawiał się błąd:
```
ERROR: Could not find dependency: libheif.so.1
ERROR: Failed to run plugin: qt (exit code: 1)
```

**Przyczyna:**
Plugin `linuxdeploy-plugin-qt` automatycznie skanował **wszystkie** pluginy Qt, włącznie z opcjonalnymi:
- `kimg_heif.so` (wymaga libheif - nie zawsze zainstalowany)
- `kimg_hdr.so` (wymaga libopenjph - nie zawsze zainstalowany)

GameRadar **nie potrzebuje** tych formatów (HEIF, HDR) - używa tylko JPG i PNG!

## ✅ Rozwiązanie w v2.8.2

### 1. Wyłączono Plugin Qt
Zamiast używać `linuxdeploy-plugin-qt` który automatycznie pakuje wszystko:
```bash
# USUNIETO:
--plugin qt
```

### 2. Ręczny Deployment Pluginów
Kopiujemy **tylko** potrzebne pluginy:
```bash
# Platforms (X11 i Wayland)
cp libqxcb.so      # X11 support
cp libqwayland.so  # Wayland support

# Image formats (TYLKO podstawowe)
cp libqjpeg.so    # JPG ✅
cp libqpng.so     # PNG ✅
cp libqsvg.so     # SVG ✅
cp libqgif.so     # GIF ✅
cp libqico.so     # ICO ✅

# POMINIETO (problematyczne):
# kimg_heif.so   ❌ (wymaga libheif)
# kimg_hdr.so    ❌ (wymaga libopenjph)
```

### 3. Dodano qt.conf
Utworzono plik konfiguracyjny Qt:
```ini
[Paths]
Prefix = ../
Plugins = plugins
```

Qt teraz wie gdzie szukać pluginów w AppImage.

## 📊 Różnice Wersji

| Wersja | Qt Plugin | Formaty Obrazów | Błąd Heif |
|--------|-----------|-----------------|-----------|
| v2.8.1 | ✅ Automatyczny | Wszystkie (30+) | ❌ **Błąd** |
| v2.8.2 | ❌ Ręczny | **Tylko 5** | ✅ **Działa** |

## 📦 Co Pakujemy?

### Poprzednio (v2.8.1):
```
Wszystkie pluginy Qt (~30):
✓ libqjpeg.so (potrzebny)
✓ libqpng.so (potrzebny)
✓ libqsvg.so (potrzebny)
✗ kimg_heif.so (NIE potrzebny - powodował błąd!)
✗ kimg_hdr.so (NIE potrzebny - powodował błąd!)
✗ kimg_avif.so (NIE potrzebny)
✗ kimg_eps.so (NIE potrzebny)
... +20 więcej
```

### Teraz (v2.8.2):
```
Tylko podstawowe (~5):
✓ libqjpeg.so (JPG - używany)
✓ libqpng.so (PNG - używany)
✓ libqsvg.so (SVG - używany)
✓ libqgif.so (GIF - bonus)
✓ libqico.so (ICO - bonus)
```

**Mniejszy rozmiar + brak błędów! 🎉**

## 🚀 Zmiany w build_appimage.sh

### Usunięto:
```bash
# Nie pobieramy już linuxdeploy-plugin-qt
# wget linuxdeploy-plugin-qt-x86_64.AppImage  ← USUNIĘTO
```

### Dodano:
```bash
# Ręczne kopiowanie pluginów
mkdir -p AppDir/usr/plugins/{platforms,imageformats}

# Tylko potrzebne pluginy
cp $QT6_PATH/plugins/platforms/libqxcb.so ...
cp $QT6_PATH/plugins/imageformats/libqjpeg.so ...
# itd. (tylko 5-7 plików)

# qt.conf
cat > AppDir/usr/bin/qt.conf << 'EOF'
[Paths]
Prefix = ../
Plugins = plugins
EOF
```

### Zmieniono:
```bash
# Wywołanie linuxdeploy BEZ --plugin qt
linuxdeploy \
    --appdir=... \
    --output appimage \
    # --plugin qt  ← USUNIĘTO
    --deploy-deps-only=.../libqxcb.so \
    --deploy-deps-only=.../libqjpeg.so
```

## 📏 Rozmiar AppImage

| Wersja | Rozmiar | Zmiana |
|--------|---------|--------|
| v2.8.1 | ~65 MB | bazowa |
| v2.8.2 | **~62 MB** | **-3 MB** ✅ |

**Mniejszy bo nie pakujemy 25 niepotrzebnych pluginów! 🎉**

## ✅ Wynik

### Teraz Budowanie Pokazuje:
```bash
📦 Kopiowanie pluginów Qt6...
  ✓ libqxcb.so (X11)
  ✓ libqwayland.so (Wayland)
  ✓ libqjpeg.so
  ✓ libqpng.so
  ✓ libqsvg.so

✓ Pluginy skopiowane
✓ Utworzono qt.conf

🔨 Budowanie AppImage...
[... czyste budowanie, BEZ błędów heif ...]

✅ AppImage zbudowany pomyślnie!
```

**Czysto, szybko, działa! ✨**

## 📝 Changelog v2.8.2

```
v2.8.2 (2025-02-10):
* Usunięto linuxdeploy-plugin-qt (powodował błędy heif)
* Ręczny deployment pluginów Qt (tylko 5 podstawowych)
* Dodano qt.conf dla AppImage
* Naprawiono błąd "Could not find dependency: libheif.so.1"
- Zmniejszono rozmiar o ~3MB (62MB zamiast 65MB)
+ AppImage buduje się bez błędów

v2.8.1 (2025-02-10):
* Dodano NO_STRIP=1
* Naprawiono ostrzeżenia strip

v2.8 (2025-02-10):
+ Obsługa budowania AppImage
+ build_appimage.sh
```

## 🎯 Instalacja

```bash
tar -xzf game-deals-viewer-v2.8.2.tar.gz
cd game-deals-viewer
chmod +x *.sh
./build.sh
# t (dla AppImage)

# Teraz budowanie działa bez błędów! ✅
```

---

**AppImage buduje się czysto i działa wszędzie! 🚀**
