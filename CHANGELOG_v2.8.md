# 📦 Wersja 2.8 - AppImage Support!

## 🎉 Główna Nowość: AppImage!

**Teraz GameRadar można zbudować jako AppImage!**

### Co to znaczy?

**Zamiast:**
```
❌ Musisz mieć Qt6 zainstalowane
❌ Różne problemy na różnych dystrybucjach
❌ Trzeba instalować zależności
```

**Masz:**
```
✅ Jeden plik działa wszędzie
✅ Nie trzeba instalować Qt6
✅ Skopiuj na USB i uruchom
✅ Działa na Arch, Mint, Ubuntu, Fedora...
```

## 📦 Jak Zbudować AppImage?

### Opcja 1: Automatycznie (Zalecane)

```bash
# Podczas kompilacji
./build.sh

# Na końcu zostaniesz zapytany:
❓ Czy zbudować również AppImage? (t/n): t

# Gotowe! Masz 2 pliki:
✓ build/GameDealsViewer (tradycyjny .bin)
✓ GameRadar-x86_64.AppImage (uniwersalny)
```

### Opcja 2: Osobno

```bash
# Najpierw skompiluj
./build.sh
# Odpowiedz "n"

# Później zbuduj AppImage
./build_appimage.sh
```

## 🚀 Jak Użyć AppImage?

### Na Tym Samym Komputerze:
```bash
./GameRadar-x86_64.AppImage
```

### Na Innym Komputerze (np. Mint):
```bash
# Skopiuj plik
scp GameRadar-x86_64.AppImage user@komputer:/home/user/

# Nadaj uprawnienia
chmod +x GameRadar-x86_64.AppImage

# Uruchom (bez instalacji Qt6!)
./GameRadar-x86_64.AppImage
```

**To wszystko! 🎉**

## 📊 Porównanie: .bin vs AppImage

| Aspekt | .bin | .AppImage |
|--------|------|-----------|
| **Rozmiar** | 2 MB | ~60 MB |
| **Zależności** | Qt6 w systemie ❌ | Wbudowane ✅ |
| **Przenośność** | Tylko zgodne dystrybucje | **Wszystkie** ✅ |
| **Instalacja Qt6** | Wymagana | **Nie trzeba** ✅ |
| **USB** | Nie zadziała bez Qt6 | **Działa** ✅ |
| **Szybkość** | Szybszy start | Trochę wolniej |
| **Aktualizacje** | Wymiana pliku | Wymiana pliku |

**Dla dystrybucji: AppImage = Lepszy wybór! 🏆**

## 🛠️ Co Robi build_appimage.sh?

### Krok 1: Pobiera Narzędzia
```
⬇️  linuxdeploy-x86_64.AppImage
⬇️  linuxdeploy-plugin-qt-x86_64.AppImage
```
(Automatycznie, tylko za pierwszym razem)

### Krok 2: Tworzy Strukturę
```
📦 GameRadar.AppDir/
   ├── usr/bin/gameradar
   ├── usr/lib/ (biblioteki Qt6)
   ├── usr/plugins/ (pluginy Qt6)
   └── gameradar.desktop
```

### Krok 3: Pakuje Qt6
```
🔍 Wykrywa Qt6 w systemie
📦 Kopiuje libQt6Core.so
📦 Kopiuje libQt6Widgets.so
📦 Kopiuje libQt6Network.so
📦 Kopiuje pluginy (Wayland, X11)
```

### Krok 4: Buduje AppImage
```
🔨 Pakuje wszystko w jeden plik
✅ GameRadar-x86_64.AppImage (60 MB)
```

## 📦 Co Jest w AppImage?

### Biblioteki (~40 MB):
```
libQt6Core.so.6
libQt6Gui.so.6
libQt6Widgets.so.6
libQt6Network.so.6
libQt6DBus.so.6
libssl.so
libcrypto.so
libstdc++.so
... i więcej
```

### Pluginy (~10 MB):
```
platforms/libqwayland.so (Wayland support)
platforms/libqxcb.so (X11 support)
imageformats/libqjpeg.so
imageformats/libqpng.so
```

### Aplikacja (~2 MB):
```
gameradar (GameDealsViewer)
```

### Razem: ~60 MB
Zawiera **wszystko** czego potrzebuje!

## 🎯 Przykład Użycia

### Developer (Arch):
```bash
# Zbuduj na Arch
./build.sh
# t (zbuduj AppImage)

# Masz: GameRadar-x86_64.AppImage
```

### Użytkownik (Mint):
```bash
# Pobierz AppImage
wget https://example.com/GameRadar-x86_64.AppImage

# NIE TRZEBA instalować Qt6!
chmod +x GameRadar-x86_64.AppImage
./GameRadar-x86_64.AppImage

# Działa! 🎉
```

## 🔧 Wymagania do Budowania

### Pakiety:
```bash
# Arch
sudo pacman -S qt6-base wget fuse2

# Ubuntu/Mint
sudo apt install qt6-base-dev wget fuse libfuse2

# Fedora
sudo dnf install qt6-qtbase wget fuse fuse-libs
```

### Automatycznie Pobierane:
- linuxdeploy
- linuxdeploy-plugin-qt

## 🆘 Rozwiązywanie Problemów

### Problem 1: "FUSE not found"
```bash
# Arch
sudo pacman -S fuse2

# Ubuntu/Mint
sudo apt install fuse libfuse2
```

**Alternatywa (bez FUSE):**
```bash
# Rozpakuj i uruchom
./GameRadar-x86_64.AppImage --appimage-extract
./squashfs-root/AppRun
```

### Problem 2: "Cannot find Qt6"
```bash
# Upewnij się że Qt6 jest zainstalowany
qmake6 --version

# Jeśli nie ma
sudo apt install qt6-base-dev  # Mint/Ubuntu
sudo pacman -S qt6-base        # Arch
```

### Problem 3: "Build failed"
```bash
# Sprawdź czy projekt jest skompilowany
ls -lh build/GameDealsViewer

# Jeśli nie ma
./build.sh
```

## 📝 Nowe Pliki w v2.8

### `build_appimage.sh` (Nowy!)
Główny skrypt budujący AppImage:
- Auto-pobiera narzędzia
- Wykrywa Qt6
- Pakuje biblioteki
- Tworzy AppImage

**~270 linii kodu**

### `APPIMAGE_BUILD.md` (Nowy!)
Kompletna dokumentacja:
- Jak zbudować AppImage
- Jak używać AppImage
- Rozwiązywanie problemów
- Porównanie formatów
- Przykłady

**~400 linii dokumentacji**

### `build.sh` (Zmodyfikowany)
Dodano pytanie o AppImage:
```bash
❓ Czy zbudować również AppImage? (t/n):
```

## 🚀 Workflow

### Dla Developerów:
```
1. Edytuj kod
2. ./build.sh
3. Odpowiedz "t" (AppImage)
4. Testuj .bin lokalnie
5. Dystrybuuj .AppImage
```

### Dla Użytkowników:
```
1. Pobierz .AppImage
2. chmod +x
3. Uruchom
4. Gotowe! 🎉
```

## 📊 Statystyki

### Build Time:
```
.bin kompilacja: ~2 minuty
AppImage pakowanie: ~1 minuta
Razem: ~3 minuty
```

### Rozmiary:
```
Źródła: ~500 KB
build/: ~2 MB
AppImage: ~60 MB
```

### Kompatybilność:
```
.bin: Arch ✅ Mint ⚠️ Ubuntu ⚠️
AppImage: Arch ✅ Mint ✅ Ubuntu ✅ Fedora ✅ Debian ✅
```

## 🎁 Bonus: Struktura Projektu

```
game-deals-viewer/
├── src/                    # Kod źródłowy
├── build/                  # Binarka .bin
├── build.sh               # Kompilacja + opcja AppImage
├── build_appimage.sh      # ← NOWY! Builder AppImage
├── run.sh                 # Launcher Arch
├── run_universal.sh       # Launcher uniwersalny
├── APPIMAGE_BUILD.md      # ← NOWY! Dokumentacja
├── MINT_INSTALL.md        # Przewodnik Mint
├── README.md              # Główny README
└── GameRadar-x86_64.AppImage  # ← NOWY! Produkt końcowy
```

## 📝 Changelog v2.8

```
v2.8 (2025-02-10):
+ Obsługa budowania AppImage
+ build_appimage.sh - automatyczny builder
+ APPIMAGE_BUILD.md - kompletna dokumentacja
+ Opcja AppImage w build.sh
+ Auto-pobieranie linuxdeploy
+ Auto-detekcja Qt6
+ Pakowanie wszystkich zależności
+ Ikona SVG dla AppImage
+ Plik .desktop dla AppImage
* Zmodyfikowano build.sh (pytanie o AppImage)
+ Jeden plik ~60MB działa wszędzie

v2.7 (2025-02-10):
+ Zakładka Szukaj
+ run_universal.sh
+ MINT_INSTALL.md

v2.6 (2025-02-10):
+ 70 ofert Steam
+ Epic Sales
```

## 🏆 Podsumowanie

### Co Daje AppImage?

**Dla Użytkowników:**
- ✅ Nie trzeba instalować Qt6
- ✅ Działa na każdej dystrybucji
- ✅ Jeden plik, zero konfiguracji
- ✅ Przenośny (USB, cloud, email)

**Dla Developerów:**
- ✅ Jedna paczka dla wszystkich
- ✅ Łatwa dystrybucja
- ✅ Nie trzeba utrzymywać repo
- ✅ Automatyczne pakowanie

**AppImage = Najlepszy format dla cross-distro aplikacji! 🚀**

---

**Ciesz się uniwersalnym GameRadar! 🎮**
