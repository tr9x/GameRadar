# 🔧 Wersja 2.9.2 - Inteligentny AppRun

## ❌ Problem w v2.9.1

Nadal błąd podwójnej ścieżki:
```
/tmp/.mount_GameRaiuWFmD/usr/bin/usr/bin/gameradar: 
Nie ma takiego pliku ani katalogu
```

### Przyczyna:

`appimagetool` lub `linuxdeploy` mogą zmieniać strukturę katalogów podczas pakowania, co powoduje że plik jest w innej lokalizacji niż oczekujemy.

## ✅ Rozwiązanie v2.9.2

### 1. Inteligentne Szukanie Pliku

AppRun teraz **szuka pliku w 3 lokalizacjach**:

```bash
# Sprawdza kolejno:
if [ -f "${HERE}/usr/bin/gameradar" ]; then
    EXEC="${HERE}/usr/bin/gameradar"
elif [ -f "${HERE}/bin/gameradar" ]; then
    EXEC="${HERE}/bin/gameradar"
elif [ -f "${HERE}/gameradar" ]; then
    EXEC="${HERE}/gameradar"
else
    echo "BŁĄD: Nie znaleziono pliku"
    exit 1
fi
```

**Efekt:**
- ✅ Znajdzie plik niezależnie gdzie jest
- ✅ Wypisuje komunikat "Używam: ścieżka"
- ✅ Informuje gdzie szukał jeśli nie znalazł

### 2. Zmiana Pakowania

Zamiast `appimagetool` używamy `linuxdeploy --output appimage` z `--custom-apprun`:

```bash
linuxdeploy \
    --appdir="$APPDIR" \
    --custom-apprun="$APPDIR/AppRun" \
    --output appimage
```

**Efekt:**
- ✅ Zachowuje nasz custom AppRun
- ✅ Nie nadpisuje struktury

### 3. Debug Output

Przed pakowaniem wyświetla strukturę AppDir:

```
📂 Struktura AppDir:
AppRun: /path/to/AppRun
gameradar: /path/to/gameradar

Zawartość AppDir:
[lista plików]

Zawartość usr/bin:
[lista plików]
```

**Efekt:**
- ✅ Widzimy gdzie faktycznie jest plik
- ✅ Łatwiej debugować problemy

## 🚀 Przebuduj i Testuj:

```bash
cd ~/seg/game-deals-viewer

# Usuń stare pliki
rm -rf GameRadar.AppDir GameRadar-x86_64.AppImage
rm -rf linuxdeploy*.AppImage appimagetool*.AppImage

# Wypakuj nową wersję
tar -xzf ~/Downloads/game-deals-viewer-v2.9.2.tar.gz --strip-components=1

# Przebuduj
chmod +x *.sh
./build.sh
# t (dla AppImage)

# Podczas budowania zobaczysz:
# "Używam: /tmp/.mount_XXX/usr/bin/gameradar"
# lub inną lokalizację

# Uruchom
./GameRadar-x86_64.AppImage

# Powinieneś zobaczyć:
# "Używam: /tmp/.mount_XXX/usr/bin/gameradar"
# "Wayland nie zadziałał, przełączam na X11..."
# [Aplikacja się uruchamia]
```

## 📊 Zmiany Techniczne

### AppRun:
```bash
+ Inteligentne szukanie pliku (3 lokalizacje)
+ Komunikat "Używam: ścieżka"
+ Rozszerzone ścieżki bibliotek (usr/lib + lib)
+ Rozszerzone ścieżki pluginów (usr/plugins + plugins)
+ Lepsze komunikaty błędów
```

### build_appimage.sh:
```bash
- Usunięto appimagetool
+ linuxdeploy z --custom-apprun
+ Debug output przed pakowaniem
+ Wyświetlanie struktury AppDir
```

## 🔍 Debug - Co Zobaczysz:

### Podczas Budowania:
```
📂 Struktura AppDir:
AppRun: GameRadar.AppDir/AppRun: Bourne-Again shell script
gameradar: GameRadar.AppDir/usr/bin/gameradar: ELF 64-bit LSB pie executable

Zawartość AppDir:
-rwxr-xr-x AppRun
-rw-r--r-- gameradar.desktop
-rw-r--r-- gameradar.svg
drwxr-xr-x usr/
```

### Podczas Uruchamiania:
```
Używam: /tmp/.mount_GameRaXXX/usr/bin/gameradar
Wayland nie zadziałał, przełączam na X11...
[Aplikacja startuje]
```

**Teraz będziemy widzieć dokładnie co się dzieje! 🔍**

## 📝 Changelog v2.9.2

```
v2.9.2 (2025-02-10):
+ Inteligentne szukanie pliku (3 lokalizacje)
+ Komunikat "Używam: ścieżka" podczas uruchomienia
+ Debug output struktury AppDir przed pakowaniem
* Zmiana z appimagetool na linuxdeploy --output appimage
* Dodano --custom-apprun do linuxdeploy
* Rozszerzone ścieżki bibliotek i pluginów
+ Lepsze komunikaty błędów jeśli plik nie znaleziony
✅ Powinno naprawić problem podwójnej ścieżki

v2.9.1 (2025-02-10):
* Próba naprawy ścieżki (niepełna)

v2.9 (2025-02-10):
+ Custom AppRun z fallbackiem
```

## 💡 Jeśli Nadal Nie Działa:

**Wyślij mi output z budowania!**

Szczególnie sekcję:
```
📂 Struktura AppDir:
...
```

I sekcję z uruchamiania:
```
Używam: ...
```

To pozwoli dokładnie zobaczyć co się dzieje!

---

**Teraz z debugowaniem powinniśmy złapać problem! 🔍**
