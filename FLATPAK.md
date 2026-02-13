# 📦 GameRadar - Flatpak (LEPSZE niż AppImage!)

## 🎯 Dlaczego Flatpak?

### AppImage (problemy):
- ❌ Skomplikowany build
- ❌ Problemy z Wayland
- ❌ Błędy ścieżek
- ❌ Niestabilny

### Flatpak (DZIAŁA!):
- ✅ **PROSTY** build
- ✅ **STABILNY** na wszystkich dystrybucjach
- ✅ Automatyczna **izolacja** (sandbox)
- ✅ **Wayland i X11** działają od razu
- ✅ Łatwa **instalacja** dla użytkowników
- ✅ Pojawia się w **menu aplikacji**

## 🚀 Szybki Start

### Krok 1: Zainstaluj narzędzia

**Arch Linux:**
```bash
sudo pacman -S flatpak flatpak-builder
```

**Ubuntu/Mint:**
```bash
sudo apt install flatpak flatpak-builder
```

**Fedora:**
```bash
sudo dnf install flatpak flatpak-builder
```

### Krok 2: Dodaj Flathub (jeśli nie ma)

```bash
flatpak remote-add --if-not-exists flathub https://flathub.org/repo/flathub.flatpakrepo
```

### Krok 3: Zbuduj i zainstaluj

```bash
chmod +x build_flatpak.sh
./build_flatpak.sh
```

**To wszystko! 🎉**

## 📖 Co Robi build_flatpak.sh?

### 1. Sprawdza narzędzia
```bash
✓ flatpak-builder jest zainstalowany
```

### 2. Instaluje runtime
```bash
⬇️  Instaluję KDE runtime 6.6 (zawiera Qt6)...
✓ KDE Runtime z Qt6 zainstalowany
```

### 3. Buduje projekt
```bash
🔨 Buduję projekt...
[kompilacja CMake]
```

### 4. Buduje Flatpak
```bash
📦 Buduję Flatpak...
[flatpak-builder...]
✓ Flatpak zbudowany!
```

### 5. Instaluje lokalnie
```bash
📥 Instaluję lokalnie...
✅ Flatpak zainstalowany!
```

## 🎮 Jak Uruchomić?

### Sposób 1: Z terminala
```bash
flatpak run io.github.gameradar.GameRadar
```

### Sposób 2: Z menu aplikacji
1. Otwórz menu aplikacji
2. Szukaj "GameRadar"
3. Kliknij! 🎮

**Działa od razu z Wayland i X11! ✅**

## 🔧 Zarządzanie

### Sprawdź czy zainstalowane:
```bash
flatpak list | grep GameRadar
```

### Uruchom:
```bash
flatpak run io.github.gameradar.GameRadar
```

### Odinstaluj:
```bash
flatpak uninstall io.github.gameradar.GameRadar
```

### Aktualizuj (po przebudowaniu):
```bash
./build_flatpak.sh
```

## 📊 Struktura Projektu

```
game-deals-viewer/
├── src/                                      # Kod źródłowy
├── io.github.gameradar.GameRadar.json       # ← Manifest Flatpak
├── io.github.gameradar.GameRadar.desktop    # ← Plik desktop
├── io.github.gameradar.GameRadar.svg        # ← Ikona
├── build_flatpak.sh                         # ← Skrypt budowania
└── CMakeLists.txt                           # (zaktualizowany)
```

## 🔍 Manifest Flatpak

**io.github.gameradar.GameRadar.json:**

```json
{
  "app-id": "io.github.gameradar.GameRadar",
  "runtime": "org.kde.Platform",        # KDE runtime (ma Qt6!)
  "runtime-version": "6.6",
  "sdk": "org.kde.Sdk",
  "command": "GameDealsViewer",
  "finish-args": [
    "--socket=wayland",           # Wayland support
    "--socket=fallback-x11",      # X11 fallback
    "--share=network",            # Dostęp do internetu (API)
    "--share=ipc",                # IPC
    "--device=dri"                # Akceleracja GPU
  ],
  "modules": [
    {
      "name": "gameradar",
      "buildsystem": "cmake-ninja",
      "sources": [ { "type": "dir", "path": "." } ]
    }
  ]
}
```

**Używamy KDE runtime bo ma Qt6 wbudowane! 🎉**

## ⚙️ Opcje Instalacji

### Instalacja Lokalna (default):
```bash
./build_flatpak.sh
# Instaluje dla bieżącego użytkownika
flatpak run io.github.gameradar.GameRadar
```

### Instalacja Systemowa:
```bash
# Edytuj build_flatpak.sh, zmień:
# --user → --system

# Lub ręcznie:
sudo flatpak install gameradar-local io.github.gameradar.GameRadar
```

### Export do pliku .flatpak:
```bash
# Zbuduj
./build_flatpak.sh

# Eksportuj
flatpak build-bundle flatpak-repo GameRadar.flatpak io.github.gameradar.GameRadar

# Teraz możesz udostępnić plik:
# GameRadar.flatpak (instalacja: flatpak install GameRadar.flatpak)
```

## 🐛 Debug

### Sprawdź logi:
```bash
flatpak run --command=sh io.github.gameradar.GameRadar
# Otworzy shell w kontenerze Flatpak
```

### Verbose output:
```bash
flatpak run --verbose io.github.gameradar.GameRadar
```

### Sprawdź pliki:
```bash
# Lokalizacja instalacji:
ls ~/.local/share/flatpak/app/io.github.gameradar.GameRadar/
```

## 📦 Porównanie Rozmiarów

| Format | Rozmiar | Zależności | Runtime |
|--------|---------|------------|---------|
| **.bin** | 2 MB | Qt6 w systemie ❌ | System |
| **AppImage** | 60 MB | Wbudowane ⚠️ | Własny |
| **Flatpak** | 2 MB + Runtime KDE (650 MB jednorazowo) | Współdzielone ✅ | KDE 6.6 |

**KDE Runtime:**
- Zawiera **Qt6** (dlatego większy niż Freedesktop)
- Instaluje się **raz**
- **Współdzielony** między wszystkimi aplikacjami Qt Flatpak
- Automatyczne **aktualizacje bezpieczeństwa**
- Używany też przez inne aplikacje KDE (Okular, Kate, itp.)

## 🎯 Zalety Flatpak

### 1. Sandbox (izolacja)
```bash
# Aplikacja ma ograniczony dostęp
--share=network    # tylko internet
--device=dri       # tylko GPU
# Bezpieczniejsze!
```

### 2. Wspólny Runtime
```bash
# Zamiast 10 aplikacji × 60MB (600MB)
# Masz 1 runtime (400MB) + 10 aplikacji × 2MB (420MB)
# Oszczędność: 180MB!
```

### 3. Automatyczne Aktualizacje
```bash
flatpak update
# Aktualizuje wszystkie aplikacje i runtime
```

### 4. Łatwa Dystrybucja
```bash
# Użytkownicy:
flatpak install flathub io.github.gameradar.GameRadar
# Lub:
flatpak install GameRadar.flatpak
```

## 🆚 AppImage vs Flatpak

| Aspekt | AppImage | Flatpak |
|--------|----------|---------|
| **Build** | Skomplikowany ❌ | Prosty ✅ |
| **Wayland** | Problemy ❌ | Działa ✅ |
| **X11** | Działa ✅ | Działa ✅ |
| **Menu** | Ręczne ❌ | Automatyczne ✅ |
| **Aktualizacje** | Ręczne ❌ | Automatyczne ✅ |
| **Sandbox** | Brak ❌ | Tak ✅ |
| **Rozmiar** | 60 MB każdy ❌ | Runtime współdzielony ✅ |

**Flatpak WYGRYWA! 🏆**

## 📝 FAQ

**Q: Czy Flatpak wymaga uprawnień root?**  
A: Nie, instalacja `--user` nie wymaga sudo.

**Q: Czy mogę usunąć Qt6 z systemu?**  
A: Tak, Flatpak ma własny runtime.

**Q: Czy działa offline?**  
A: Tak (po instalacji runtime).

**Q: Jak zaktualizować?**  
A: `./build_flatpak.sh` lub `flatpak update`

**Q: Czy mogę udostępnić na Flathub?**  
A: Tak! Submit PR na github.com/flathub/flathub

## ✅ Podsumowanie

### AppImage:
- Problemy z Wayland ❌
- Błędy ścieżek ❌
- Skomplikowany build ❌
- **NIE POLECAMY**

### Flatpak:
- Działa stabilnie ✅
- Prosty build ✅
- Menu aplikacji ✅
- **POLECAMY! 🎉**

---

**Flatpak to dużo lepsze rozwiązanie! 🚀**
