# 📦 GameRadar - Budowanie AppImage

## 🎯 Co to jest AppImage?

**AppImage** to format pakietu aplikacji dla Linuxa, który:
- ✅ Działa na **każdej dystrybucji** (Arch, Ubuntu, Mint, Fedora, Debian...)
- ✅ **Nie wymaga instalacji** - po prostu uruchom
- ✅ Zawiera **wszystkie zależności** (w tym Qt6)
- ✅ **Przenośny** - skopiuj na USB i uruchom gdzie chcesz
- ✅ **Jeden plik** - łatwy w dystrybucji

## 🚀 Szybki Start

### Opcja 1: Automatyczne (podczas kompilacji)

```bash
# Podczas kompilacji zostaniesz zapytany:
./build.sh

# Na końcu zobaczysz:
❓ Czy zbudować również AppImage? (t/n): t

# AppImage zostanie zbudowany automatycznie!
```

### Opcja 2: Manualne (po kompilacji)

```bash
# Najpierw skompiluj projekt
./build.sh

# Odpowiedz "n" na pytanie o AppImage

# Później zbuduj AppImage osobno:
./build_appimage.sh
```

## 📋 Wymagania

### Do Budowania AppImage:

**Pakiety systemowe:**
```bash
# Arch Linux
sudo pacman -S qt6-base wget fuse2

# Ubuntu/Mint/Debian
sudo apt install qt6-base-dev wget fuse libfuse2

# Fedora
sudo dnf install qt6-qtbase wget fuse fuse-libs
```

**Narzędzia (pobierane automatycznie):**
- `linuxdeploy-x86_64.AppImage` (pobierany przez skrypt)
- `linuxdeploy-plugin-qt-x86_64.AppImage` (pobierany przez skrypt)

## 🔨 Jak Działa build_appimage.sh?

### Krok 1: Sprawdzenie
```
✓ Sprawdza czy projekt jest skompilowany
✓ Sprawdza czy istnieje build/GameDealsViewer
```

### Krok 2: Pobieranie Narzędzi
```
⬇️  Pobiera linuxdeploy (jeśli nie ma)
⬇️  Pobiera linuxdeploy-plugin-qt (jeśli nie ma)
```

### Krok 3: Tworzenie Struktury
```
📦 Tworzy katalog GameRadar.AppDir/
📦 Kopiuje plik wykonywalny
📦 Tworzy plik .desktop
📦 Tworzy ikonę SVG
```

### Krok 4: Pakowanie Qt6
```
🔍 Wykrywa Qt6 w systemie
📦 Kopiuje biblioteki Qt6
📦 Kopiuje pluginy Qt6
📦 Ustawia zależności
```

### Krok 5: Budowanie AppImage
```
🔨 Uruchamia linuxdeploy
🔨 Pakuje wszystko w jeden plik
✅ Tworzy GameRadar-x86_64.AppImage
```

## 📊 Struktura AppImage

```
GameRadar-x86_64.AppImage (jeden plik ~50-80 MB)
│
├── usr/
│   ├── bin/
│   │   └── gameradar (plik wykonywalny)
│   │
│   ├── lib/
│   │   ├── libQt6Core.so.6
│   │   ├── libQt6Widgets.so.6
│   │   ├── libQt6Network.so.6
│   │   └── ... (wszystkie zależności)
│   │
│   └── plugins/
│       └── platforms/
│           ├── libqwayland.so
│           └── libqxcb.so
│
└── AppRun (launcher)
```

## 🎮 Użycie AppImage

### Na Komputerze Gdzie Zbudowano:
```bash
# Po zbudowaniu:
./GameRadar-x86_64.AppImage
```

### Na Innym Komputerze:
```bash
# 1. Skopiuj plik (USB, scp, wget...)
scp GameRadar-x86_64.AppImage user@komputer:/home/user/

# 2. Nadaj uprawnienia
chmod +x GameRadar-x86_64.AppImage

# 3. Uruchom
./GameRadar-x86_64.AppImage
```

### Integracja z Systemem (opcjonalnie):
```bash
# Stwórz link w Applications
mkdir -p ~/.local/bin
cp GameRadar-x86_64.AppImage ~/.local/bin/gameradar
chmod +x ~/.local/bin/gameradar

# Dodaj do PATH (jeśli nie jest)
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc

# Teraz możesz uruchomić z dowolnego miejsca:
gameradar
```

## 🔧 Rozwiązywanie Problemów

### Problem 0: Ostrzeżenia "Strip call failed" podczas budowania

**To jest NORMALNE i niegroźne!**

```
ERROR: Strip call failed: unknown type [0x13] section `.relr.dyn'
```

**Przyczyna:** Nowsze biblioteki Arch Linux używają `.relr.dyn` którego starsza wersja `strip` w linuxdeploy nie rozpoznaje.

**Skutek:** AppImage **BĘDZIE DZIAŁAŁ** - tylko będzie trochę większy (symbole debugowe nie zostały usunięte).

**Rozwiązanie:** Zignoruj te ostrzeżenia - skrypt automatycznie ustawia `NO_STRIP=1`.

**AppImage powstanie pomyślnie mimo tych ostrzeżeń! ✅**

### Problem 1: "FUSE not found"

**Arch:**
```bash
sudo pacman -S fuse2
```

**Ubuntu/Mint:**
```bash
sudo apt install fuse libfuse2
```

**Rozwiązanie alternatywne (bez FUSE):**
```bash
# Rozpakuj AppImage i uruchom bezpośrednio
./GameRadar-x86_64.AppImage --appimage-extract
./squashfs-root/AppRun
```

### Problem 2: "Cannot find Qt6"

```bash
# Sprawdź gdzie jest Qt6
qmake6 -query QT_INSTALL_LIBS

# Ustaw QMAKE przed budowaniem
export QMAKE=/usr/bin/qmake6
./build_appimage.sh
```

### Problem 3: "linuxdeploy failed"

```bash
# Usuń stare narzędzia i pobierz ponownie
rm -f linuxdeploy*.AppImage
./build_appimage.sh
```

### Problem 4: AppImage jest za duży

```bash
# Normalny rozmiar: 50-80 MB
# Jeśli > 150 MB, sprawdź co zostało spakowane:

./GameRadar-x86_64.AppImage --appimage-extract
du -sh squashfs-root/*
```

## 📦 Co Jest Spakowane w AppImage?

### Biblioteki Qt6:
- `libQt6Core.so.6`
- `libQt6Gui.so.6`
- `libQt6Widgets.so.6`
- `libQt6Network.so.6`
- `libQt6DBus.so.6`

### Pluginy Qt6:
- `platforms/libqwayland.so` (Wayland)
- `platforms/libqxcb.so` (X11)
- `imageformats/libqjpeg.so`
- `imageformats/libqpng.so`

### Zależności Systemowe:
- `libssl.so`
- `libcrypto.so`
- `libstdc++.so`
- `libgcc_s.so`

### Plik Wykonywalny:
- `gameradar` (GameDealsViewer przemianowany)

## 🎯 Zalety AppImage

### Dla Użytkownika:
✅ Nie trzeba instalować Qt6  
✅ Nie trzeba mieć uprawnień sudo  
✅ Działa od razu po pobraniu  
✅ Można uruchomić z USB  
✅ Nie konfliktuje z systemem  

### Dla Developera:
✅ Jedna paczka dla wszystkich dystrybucji  
✅ Łatwa dystrybucja (jeden plik)  
✅ Testowanie na różnych systemach  
✅ Nie trzeba utrzymywać repo dla każdej dystrybucji  

## 📊 Porównanie Formatów

| Format | Rozmiar | Instalacja | Zależności | Dystrybucje |
|--------|---------|------------|------------|-------------|
| `.bin` | 2 MB | Nie | Qt6 w systemie | Tylko ze zgodnymi bibliotekami |
| `.AppImage` | 60 MB | Nie | Wbudowane | **Wszystkie** |
| `.deb` | 2 MB | Tak (dpkg) | Qt6 w repo | Ubuntu/Debian/Mint |
| `.rpm` | 2 MB | Tak (rpm) | Qt6 w repo | Fedora/RHEL/openSUSE |
| Flatpak | 70 MB | Tak (flatpak) | Runtime | Wszystkie (wymaga Flatpak) |
| Snap | 65 MB | Tak (snap) | Wbudowane | Wszystkie (wymaga snapd) |

**AppImage = Najlepszy kompromis!** 🏆

## 🚀 Dystrybucja AppImage

### GitHub Releases:
```bash
# Tag release
git tag v2.7.0
git push --tags

# Upload AppImage
gh release create v2.7.0 GameRadar-x86_64.AppImage
```

### Bezpośredni Download:
```bash
# Użytkownicy pobierają i uruchamiają:
wget https://github.com/user/repo/releases/download/v2.7/GameRadar-x86_64.AppImage
chmod +x GameRadar-x86_64.AppImage
./GameRadar-x86_64.AppImage
```

## 📝 Przykładowa Sesja Budowania

```bash
$ ./build.sh
[... kompilacja ...]

❓ Czy zbudować również AppImage? (t/n): t

════════════════════════════════════════
   🎮 GameRadar AppImage Builder 🎮   
════════════════════════════════════════

✓ Znaleziono plik wykonywalny

⬇️  Pobieranie linuxdeploy...
[====================] 100%

⬇️  Pobieranie linuxdeploy-plugin-qt...
[====================] 100%

✓ Narzędzia gotowe

📦 Przygotowywanie struktury AppDir...
✓ Struktura AppDir gotowa

🔍 Wykrywanie Qt6...
✓ Znaleziono Qt6: /usr/lib/x86_64-linux-gnu/qt6

🔨 Budowanie AppImage...
[... linuxdeploy output ...]

════════════════════════════════════════
   ✅ AppImage zbudowany pomyślnie!   
════════════════════════════════════════

📦 Plik: GameRadar-x86_64.AppImage
📏 Rozmiar: 58M

Jak uruchomić:
  ./GameRadar-x86_64.AppImage

✓ AppImage działa na każdej dystrybucji Linux!
✓ Nie wymaga instalacji zależności!
✓ Przenieś plik gdzie chcesz i uruchom!
```

## 🎉 Gotowe!

Teraz masz:
- ✅ `build/GameDealsViewer` - plik .bin (wymaga Qt6 w systemie)
- ✅ `GameRadar-x86_64.AppImage` - uniwersalny plik (działa wszędzie)

**AppImage to najlepszy sposób na dystrybucję! 🚀**
