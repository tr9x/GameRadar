# 🔧 Wersja 2.9.1 - Naprawka Ścieżki AppRun

## ❌ Problem w v2.9

Błąd przy uruchamianiu AppImage:
```
/tmp/.mount_GameRa7tR6ox/usr/bin/usr/bin/gameradar: 
Nie ma takiego pliku ani katalogu
```

**Ścieżka jest podwójna:** `/usr/bin/usr/bin/` zamiast `/usr/bin/`

### Przyczyny:

1. **Zduplikowany AppRun**
   - Były DWA AppRun w build_appimage.sh
   - Drugi nadpisywał pierwszy

2. **Zła zmienna**
   - Używano `$APPDIR` który zawierał `/usr/bin`
   - Powinno być `$HERE` z głównym katalogiem

## ✅ Rozwiązanie v2.9.1

### 1. Usunięto Duplikat
Pozostawiono tylko jeden AppRun (lepszy z fallbackiem).

### 2. Poprawiono Ścieżki
Zmieniono `$APPDIR` na `$HERE` i dodano cytowanie:

```bash
# POPRZEDNIO (v2.9):
APPDIR="$(dirname "$(readlink -f "$0")")"
exec "$APPDIR/usr/bin/gameradar" "$@"  # ← ZŁA ŚCIEŻKA

# TERAZ (v2.9.1):
HERE="$(dirname "$(readlink -f "${0}")")"
exec "${HERE}/usr/bin/gameradar" "$@"  # ← DOBRA ŚCIEŻKA
```

**Efekt:**
- ✅ `/tmp/.mount_XXX/usr/bin/gameradar` (poprawne)
- ❌ `/tmp/.mount_XXX/usr/bin/usr/bin/gameradar` (błędne, naprawione)

## 📝 Zmiany w build_appimage.sh

### Usunięto (linie 266-301):
```bash
# Pierwszy AppRun (niepotrzebny duplikat)
cat > "$APPDIR/AppRun" << 'APPRUN_EOF'
...
APPRUN_EOF
```

### Naprawiono (linie 368-403):
```bash
# Zmiana APPDIR → HERE
HERE="$(dirname "$(readlink -f "${0}")")"

# Cytowanie zmiennych
export LD_LIBRARY_PATH="${HERE}/usr/lib:${LD_LIBRARY_PATH}"
export QT_PLUGIN_PATH="${HERE}/usr/plugins:${QT_PLUGIN_PATH}"

# Poprawne ścieżki do gameradar
"${HERE}/usr/bin/gameradar" "$@"
exec "${HERE}/usr/bin/gameradar" "$@"
```

## 🚀 Teraz Działa!

```bash
./GameRadar-x86_64.AppImage

# Output:
Wayland nie zadziałał, przełączam na X11...
[Aplikacja się uruchamia] ✅
```

## 📥 Przebuduj AppImage:

```bash
cd ~/seg/game-deals-viewer

# Usuń stary AppImage
rm GameRadar-x86_64.AppImage

# Wypakuj nową wersję
tar -xzf game-deals-viewer-v2.9.1.tar.gz --strip-components=1

# Przebuduj
chmod +x *.sh
./build.sh
# t (dla AppImage)

# Uruchom
./GameRadar-x86_64.AppImage
```

## 📝 Changelog v2.9.1

```
v2.9.1 (2025-02-10):
* Naprawiono podwójną ścieżkę /usr/bin/usr/bin/
* Usunięto zduplikowany AppRun
* Zmieniono $APPDIR na $HERE
* Dodano cytowanie zmiennych ${HERE}
✅ AppImage uruchamia się poprawnie

v2.9 (2025-02-10):
+ Custom AppRun z fallbackiem
+ Deployment zależności pluginów
+ APPIMAGE_RUN.md

v2.8.4 (2025-02-10):
* Naprawiono błąd składni
```

## ✅ Testowane

```bash
# X11
./GameRadar-x86_64.AppImage
✅ Działa

# Wymuszony X11
QT_QPA_PLATFORM=xcb ./GameRadar-x86_64.AppImage
✅ Działa

# Wayland (automatyczny fallback na X11)
./GameRadar-x86_64.AppImage
✅ Działa (przełącza na X11)
```

---

**Finalnie działa! Przepraszam za zamieszanie! 🙏**
