# 🐧 GameRadar - Uruchomienie na Linux Mint

## 📋 Wymagania

### Biblioteki Qt6
GameRadar wymaga **Qt6** (nie Qt5!). Linux Mint domyślnie ma Qt5.

## 🚀 Szybki Start (Linux Mint 21+)

### Krok 1: Zainstaluj Qt6
```bash
sudo apt update
sudo apt install qt6-base-dev libqt6network6 qt6-base-private-dev
```

### Krok 2: Rozpakuj i skompiluj
```bash
# Rozpakuj archiwum
tar -xzf game-deals-viewer-v2.7.tar.gz
cd game-deals-viewer

# Nadaj uprawnienia
chmod +x *.sh

# Skompiluj
./build.sh
```

### Krok 3: Uruchom
```bash
# Uniwersalny skrypt (auto-wykrywa Mint)
./run_universal.sh
```

## 🔧 Rozwiązywanie Problemów

### Problem 1: "libQt6Core.so.6: cannot open shared object file"

**Przyczyna:** Brak Qt6

**Rozwiązanie:**
```bash
sudo apt install qt6-base-dev libqt6network6
```

### Problem 2: "cmake: command not found"

**Rozwiązanie:**
```bash
sudo apt install cmake build-essential
```

### Problem 3: "Segmentation fault"

**Przyczyna:** Niewłaściwa wersja Qt6 lub brak bibliotek

**Rozwiązanie:**
```bash
# Sprawdź wersję Qt6
qmake6 --version

# Jeśli nie ma qmake6
sudo apt install qt6-qmake

# Przebuduj od nowa
rm -rf build
./build.sh
```

### Problem 4: Program się nie uruchamia (brak ikony)

**Rozwiązanie 1 - Terminal:**
```bash
cd game-deals-viewer
./run_universal.sh
```

**Rozwiązanie 2 - Kreator aplikacji:**
```bash
# Stwórz plik .desktop
nano ~/.local/share/applications/gameradar.desktop
```

Wklej:
```ini
[Desktop Entry]
Type=Application
Name=GameRadar
Comment=Steam, Epic & GOG Deals Viewer
Exec=/ścieżka/do/game-deals-viewer/run_universal.sh
Icon=applications-games
Terminal=false
Categories=Game;
```

Zamień `/ścieżka/do/` na prawdziwą ścieżkę!

## 📦 Zależności dla Różnych Wersji Mint

### Linux Mint 21.x (Ubuntu 22.04 base)
```bash
sudo apt install qt6-base-dev libqt6network6 cmake build-essential
```

### Linux Mint 20.x (Ubuntu 20.04 base)
**UWAGA:** Qt6 nie jest w oficjalnych repo!

**Opcja A - Dodaj PPA:**
```bash
sudo add-apt-repository ppa:ubuntu-toolchain-r/ppa
sudo apt update
sudo apt install qt6-base-dev libqt6network6
```

**Opcja B - Zainstaluj ze źródeł:**
```bash
# To jest bardziej skomplikowane, lepiej zaktualizuj Mint do 21.x
```

### Linux Mint 22 (nadchodzący)
```bash
# Qt6 będzie domyślnie
sudo apt install qt6-base-dev libqt6network6
```

## 🎯 Weryfikacja Instalacji

### Sprawdź Qt6:
```bash
dpkg -l | grep qt6
```

Powinieneś zobaczyć:
```
ii  libqt6core6:amd64       6.2.4+dfsg-2ubuntu1    amd64  Qt 6 core module
ii  libqt6gui6:amd64        6.2.4+dfsg-2ubuntu1    amd64  Qt 6 GUI module
ii  libqt6network6:amd64    6.2.4+dfsg-2ubuntu1    amd64  Qt 6 network module
ii  libqt6widgets6:amd64    6.2.4+dfsg-2ubuntu1    amd64  Qt 6 widgets module
```

### Sprawdź czy biblioteki są dostępne:
```bash
ldconfig -p | grep libQt6
```

Powinieneś zobaczyć:
```
libQt6Widgets.so.6 (libc6,x86-64) => /usr/lib/x86_64-linux-gnu/libQt6Widgets.so.6
libQt6Network.so.6 (libc6,x86-64) => /usr/lib/x86_64-linux-gnu/libQt6Network.so.6
libQt6Core.so.6 (libc6,x86-64) => /usr/lib/x86_64-linux-gnu/libQt6Core.so.6
```

## 🔍 Debug Mode

Jeśli program nie działa, uruchom z debugiem:
```bash
cd game-deals-viewer
./build/GameDealsViewer 2>&1 | tee debug.log
```

To zapisze logi do pliku `debug.log`.

## 💡 Wskazówki

### Dla doświadczonych użytkowników:
```bash
# Sprawdź zależności binarki
ldd ./build/GameDealsViewer

# Sprawdź co brakuje
ldd ./build/GameDealsViewer | grep "not found"
```

### Jeśli brakuje Qt6:
```bash
# Wyszukaj dostępne pakiety Qt6
apt search qt6 | grep base

# Zainstaluj wszystko co związane z Qt6 base
sudo apt install qt6-base-*
```

## 📝 Różnice Arch vs Mint

| Aspekt | Arch Linux | Linux Mint |
|--------|-----------|------------|
| Menadżer pakietów | `pacman` | `apt` |
| Pakiety Qt6 | Domyślnie dostępne | Wymaga instalacji |
| Nazwy pakietów | `qt6-base` | `qt6-base-dev` |
| Uruchomienie | `./run.sh` | `./run_universal.sh` |
| Auto-detekcja | ✅ | ✅ (w run_universal.sh) |

## 🎮 Po Instalacji

Program powinien się uruchomić i pokazać:
- Zakładkę **Oferty** - promocje Steam, Epic, GOG
- Zakładkę **Szukaj** - porównywarka cen
- Zakładkę **Wesprzyj** - info o autorze
- Zakładkę **Ustawienia** - wybór języka

## 🆘 Nadal Nie Działa?

### Zbierz informacje:
```bash
echo "=== Informacje o systemie ==="
cat /etc/os-release
echo ""
echo "=== Wersja Qt6 ==="
dpkg -l | grep qt6 | grep ^ii
echo ""
echo "=== Zależności GameRadar ==="
ldd ./build/GameDealsViewer | grep "not found"
echo ""
echo "=== Logi kompilacji ==="
cat build.log
```

Wyślij wynik autom projektu lub otwórz issue na GitHub.

## ✅ Checklist Instalacji

- [ ] Mint 21.x lub nowszy?
- [ ] Qt6 zainstalowane? (`sudo apt install qt6-base-dev`)
- [ ] Skompilowane? (`./build.sh`)
- [ ] Uruchomione? (`./run_universal.sh`)
- [ ] Działa? 🎉

---

**Powodzenia! 🚀**
