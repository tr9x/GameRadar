# 🚀 GameRadar AppImage - Przewodnik Uruchamiania

## ⚡ Szybki Start

```bash
chmod +x GameRadar-x86_64.AppImage
./GameRadar-x86_64.AppImage
```

## 🖥️ Obsługa Wayland vs X11

AppImage **automatycznie** wybiera najlepszą platformę:

### Wayland:
```bash
# Jeśli WAYLAND_DISPLAY jest ustawione i plugin dostępny
✓ Używa Wayland
```

### X11:
```bash
# W każdym innym przypadku
✓ Używa X11 (XCB)
```

### Ręczne Wymuszenie X11:
```bash
# Jeśli masz problemy z Wayland
QT_QPA_PLATFORM=xcb ./GameRadar-x86_64.AppImage
```

## ❌ Rozwiązywanie Problemów

### Problem 1: Błędy Wayland

**Objawy:**
```
qt.qpa.wayland: No shell integration named "xdg-shell" found
qt.qpa.plugin: Could not load the Qt platform plugin "wayland"
```

**Rozwiązanie 1 - Wymuś X11:**
```bash
QT_QPA_PLATFORM=xcb ./GameRadar-x86_64.AppImage
```

**Rozwiązanie 2 - Alias w .bashrc:**
```bash
echo 'alias gameradar="QT_QPA_PLATFORM=xcb ~/ścieżka/do/GameRadar-x86_64.AppImage"' >> ~/.bashrc
source ~/.bashrc
```

**Rozwiązanie 3 - Skrypt wrapper:**
```bash
cat > ~/gameradar.sh << 'EOF'
#!/bin/bash
QT_QPA_PLATFORM=xcb ~/ścieżka/do/GameRadar-x86_64.AppImage "$@"
EOF
chmod +x ~/gameradar.sh
```

### Problem 2: "Cannot execute binary file"

**Rozwiązanie:**
```bash
chmod +x GameRadar-x86_64.AppImage
```

### Problem 3: "FUSE not found"

**Arch:**
```bash
sudo pacman -S fuse2
```

**Ubuntu/Mint:**
```bash
sudo apt install fuse libfuse2
```

**Bez FUSE (ekstrakacja):**
```bash
./GameRadar-x86_64.AppImage --appimage-extract
./squashfs-root/AppRun
```

### Problem 4: Segmentation fault

**Sprawdź zależności:**
```bash
# Rozpakuj AppImage
./GameRadar-x86_64.AppImage --appimage-extract

# Sprawdź brakujące biblioteki
ldd squashfs-root/usr/bin/gameradar | grep "not found"

# Jeśli coś brakuje, zainstaluj lub zbuduj na innym systemie
```

## 🎨 Integracja z Systemem

### Utworzenie Ikony na Pulpicie

**Automatycznie (AppImageLauncher):**
```bash
# Zainstaluj AppImageLauncher
sudo pacman -S appimagelauncher  # Arch
sudo apt install appimagelauncher # Ubuntu/Mint

# Po uruchomieniu AppImage zostanie dodany do menu
```

**Ręcznie (.desktop file):**
```bash
cat > ~/.local/share/applications/gameradar.desktop << EOF
[Desktop Entry]
Type=Application
Name=GameRadar
Comment=Steam, Epic & GOG Deals Viewer
Exec=/pełna/ścieżka/do/GameRadar-x86_64.AppImage
Icon=applications-games
Terminal=false
Categories=Game;Utility;
EOF

# Odśwież bazę aplikacji
update-desktop-database ~/.local/share/applications/
```

### Dodanie do PATH

```bash
# Skopiuj do ~/.local/bin
mkdir -p ~/.local/bin
cp GameRadar-x86_64.AppImage ~/.local/bin/gameradar
chmod +x ~/.local/bin/gameradar

# Dodaj ~/.local/bin do PATH jeśli nie ma
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc

# Teraz możesz uruchomić z dowolnego miejsca:
gameradar
```

## 🔍 Debug Mode

```bash
# Pełne logi Qt
QT_DEBUG_PLUGINS=1 ./GameRadar-x86_64.AppImage

# Tylko logi platformy
QT_LOGGING_RULES="qt.qpa.*=true" ./GameRadar-x86_64.AppImage

# Z wymuszonym X11 i logami
QT_QPA_PLATFORM=xcb QT_DEBUG_PLUGINS=1 ./GameRadar-x86_64.AppImage
```

## 📋 Zmienne Środowiskowe

AppImage rozpoznaje następujące zmienne:

| Zmienna | Wartość | Efekt |
|---------|---------|-------|
| `QT_QPA_PLATFORM` | `xcb` | Wymuś X11 |
| `QT_QPA_PLATFORM` | `wayland` | Wymuś Wayland |
| `QT_AUTO_SCREEN_SCALE_FACTOR` | `1` | HiDPI scaling |
| `QT_DEBUG_PLUGINS` | `1` | Debug pluginów |

## 🖱️ Uruchomienie przez Menedżer Plików

### Nautilus (GNOME):
1. Kliknij prawym → Właściwości
2. Zakładka "Uprawnienia"
3. Zaznacz "Zezwól na wykonywanie pliku jako programu"
4. Zamknij
5. Kliknij dwukrotnie na plik

### Dolphin (KDE):
1. Kliknij prawym → Właściwości
2. Zakładka "Uprawnienia"
3. Zaznacz "Wykonywanie"
4. Zamknij
5. Kliknij dwukrotnie na plik

### Thunar (XFCE):
1. Kliknij prawym → Właściwości
2. Zakładka "Uprawnienia"
3. Zaznacz "Pozwól na wykonywanie"
4. Zamknij
5. Kliknij dwukrotnie na plik

## 🔄 Aktualizacja

```bash
# Po prostu zastąp stary plik nowym
mv GameRadar-x86_64.AppImage GameRadar-x86_64.AppImage.old
cp ~/Downloads/GameRadar-x86_64.AppImage ./
chmod +x GameRadar-x86_64.AppImage
```

## 🗑️ Dezinstalacja

```bash
# Usuń plik AppImage
rm GameRadar-x86_64.AppImage

# Usuń konfigurację (jeśli istnieje)
rm -rf ~/.config/GameRadar

# Usuń cache (jeśli istnieje)
rm -rf ~/.cache/GameRadar

# Usuń wpis z menu (jeśli dodano ręcznie)
rm ~/.local/share/applications/gameradar.desktop
```

## 💡 Wskazówki

### HiDPI / 4K Display:
```bash
# Automatyczne skalowanie
QT_AUTO_SCREEN_SCALE_FACTOR=1 ./GameRadar-x86_64.AppImage

# Lub ustaw współczynnik ręcznie
QT_SCALE_FACTOR=2 ./GameRadar-x86_64.AppImage
```

### Ciemny Motyw (jeśli wspierany przez system):
```bash
# AppImage używa motywu systemowego automatycznie
# Nie trzeba nic ustawiać!
```

### Uruchomienie na Starszych Dystrybucjach:
AppImage wymaga:
- Kernel 2.6.32+
- GLIBC 2.17+ (z 2012 roku)

Jeśli masz starszy system, AppImage **nie zadziała**.

## ❓ FAQ

**Q: Czy AppImage instaluje coś w systemie?**  
A: NIE. Wszystko jest w jednym pliku.

**Q: Czy mogę uruchomić z USB?**  
A: TAK. Skopiuj plik i uruchom.

**Q: Czy działa na Fedora/openSUSE/Debian?**  
A: TAK. Działa na wszystkich dystrybucjach z X11/Wayland.

**Q: Czy AppImage się auto-aktualizuje?**  
A: NIE. Pobierz nową wersję ręcznie.

**Q: Mogę usunąć Qt6 z systemu?**  
A: TAK. AppImage ma własne biblioteki.

---

**Problemy? Otwórz issue na GitHub! 🐛**
