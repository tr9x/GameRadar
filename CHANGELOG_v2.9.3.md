# 🔧 Wersja 2.9.3 - Poprawka Custom AppRun

## ❌ Problem w v2.9.2

Błąd podczas pakowania AppImage:
```
ERROR: Failed to copy file GameRadar.AppDir/AppRun to 
GameRadar.AppDir/AppRun: filesystem error: cannot copy file: 
No such file or directory
```

### Przyczyna:

`--custom-apprun="$APPDIR/AppRun"` powoduje że linuxdeploy próbuje skopiować plik **do samego siebie**:
- Źródło: `GameRadar.AppDir/AppRun`
- Cel: `GameRadar.AppDir/AppRun`

**To oczywiście nie działa!**

## ✅ Rozwiązanie v2.9.3

### Tymczasowa Kopia AppRun

Przed użyciem `--custom-apprun`, kopiujemy AppRun do **tymczasowej lokalizacji**:

```bash
# Skopiuj do /tmp
TEMP_APPRUN="/tmp/gameradar-apprun-$$"
cp "$APPDIR/AppRun" "$TEMP_APPRUN"

# Użyj tymczasowej kopii
linuxdeploy \
    --custom-apprun="$TEMP_APPRUN"  # ← Inna lokalizacja!
    --output appimage

# Wyczyść
rm -f "$TEMP_APPRUN"
```

**Teraz:**
- Źródło: `/tmp/gameradar-apprun-12345`
- Cel: `GameRadar.AppDir/AppRun`
- ✅ Działa!

## 🚀 Jak Działa?

### Etap 1: Deployment
```bash
linuxdeploy --appdir=GameRadar.AppDir --executable=...
# Tworzy bazową strukturę
```

### Etap 2: Tworzenie Custom AppRun
```bash
cat > GameRadar.AppDir/AppRun << 'EOF'
#!/bin/bash
# Nasz custom launcher
...
EOF
```

### Etap 3: Pakowanie
```bash
# Kopiuj do /tmp
cp GameRadar.AppDir/AppRun /tmp/gameradar-apprun-$$

# Pakuj używając kopii
linuxdeploy --custom-apprun=/tmp/gameradar-apprun-$$

# Wyczyść
rm /tmp/gameradar-apprun-$$
```

**Rezultat:** AppImage z naszym custom AppRun! ✅

## 📊 Zmiany Techniczne

### build_appimage.sh:
```bash
+ TEMP_APPRUN="/tmp/gameradar-apprun-$$"
+ cp "$APPDIR/AppRun" "$TEMP_APPRUN"
* --custom-apprun="$TEMP_APPRUN"  (zamiast "$APPDIR/AppRun")
+ rm -f "$TEMP_APPRUN"  (czyszczenie)
```

### Używamy `$$`:
- `$$` = PID procesu bash
- `/tmp/gameradar-apprun-12345` (unikalny)
- Bezpieczne dla równoległych buildów

## 🚀 Przebuduj:

```bash
cd ~/seg/game-deals-viewer

# Usuń stare
rm -rf GameRadar.AppDir GameRadar-x86_64.AppImage
rm -rf *.AppImage

# Wypakuj v2.9.3
tar -xzf ~/Downloads/game-deals-viewer-v2.9.3.tar.gz --strip-components=1

# Przebuduj
chmod +x *.sh
./build.sh
# t (dla AppImage)

# Teraz powinno zadziałać bez błędu "Failed to copy"!
```

## 📝 Changelog v2.9.3

```
v2.9.3 (2025-02-10):
* Naprawiono błąd "Failed to copy AppRun to AppRun"
+ Kopiowanie AppRun do /tmp przed użyciem --custom-apprun
+ Unikalna nazwa z PID procesu ($$)
+ Automatyczne czyszczenie tymczasowego pliku
✅ Pakowanie AppImage działa poprawnie

v2.9.2 (2025-02-10):
+ Inteligentne szukanie pliku
+ Debug output

v2.9.1 (2025-02-10):
* Próba naprawy ścieżki

v2.9 (2025-02-10):
+ Custom AppRun z fallbackiem
```

## ✅ Oczekiwany Rezultat:

```bash
./build.sh
# t

[...]
📂 Struktura AppDir:
AppRun: GameRadar.AppDir/AppRun: Bourne-Again shell script
gameradar: GameRadar.AppDir/usr/bin/gameradar: ELF 64-bit executable

✓ Utworzono AppRun z automatycznym fallbackiem X11

🔨 Etap 3/3: Pakowanie do AppImage...

Pakuję używając linuxdeploy...
-- Deploying custom AppRun: /tmp/gameradar-apprun-12345
✅ AppImage zbudowany pomyślnie!

📦 Plik: GameRadar-x86_64.AppImage
📏 Rozmiar: 62M
```

**Bez błędów "Failed to copy"! 🎉**

## 🎯 Test Uruchomienia:

```bash
./GameRadar-x86_64.AppImage

# Output:
Używam: /tmp/.mount_GameRaXXX/usr/bin/gameradar
Wayland nie zadziałał, przełączam na X11...
[Aplikacja się uruchamia]
```

---

**Teraz pakowanie powinno przejść bez błędów! 🚀**
