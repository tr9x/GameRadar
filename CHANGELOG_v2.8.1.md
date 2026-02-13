# 🔧 Wersja 2.8.1 - Poprawka AppImage

## ✅ Co Naprawiono?

### Strip Errors na Arch Linux

**Problem:**
Podczas budowania AppImage na Arch pojawiały się ostrzeżenia:
```
ERROR: Strip call failed: unknown type [0x13] section `.relr.dyn'
```

**Przyczyna:**
Nowsze biblioteki w Arch używają `.relr.dyn` - nowego formatu, którego linuxdeploy nie rozpoznaje.

**Rozwiązanie:**
Dodano `export NO_STRIP=1` w build_appimage.sh - wyłącza optymalizację `strip`.

**Skutek:**
- ✅ AppImage buduje się **bez błędów**
- ✅ Działa **normalnie**
- ⚠️ Plik jest o ~5MB większy (symbole debug zostają)

## 📦 Wynik

| Wersja | Strip | Rozmiar | Błędy |
|--------|-------|---------|-------|
| v2.8 | Włączony | ~60 MB | ❌ Wiele ostrzeżeń |
| v2.8.1 | **Wyłączony** | ~65 MB | ✅ **Bez ostrzeżeń** |

**Różnica:** +5MB, ale za to budowanie jest czyste! 🎉

## 📝 Zmiany

### build_appimage.sh:
```bash
# DODANO:
export NO_STRIP=1  # Wyłącz strip - nowsze Arch libs
```

### APPIMAGE_BUILD.md:
```markdown
## Problem 0: Ostrzeżenia "Strip call failed"
To jest NORMALNE i niegroźne!
AppImage będzie działał mimo ostrzeżeń.
```

## 🚀 Instalacja

```bash
tar -xzf game-deals-viewer-v2.8.1.tar.gz
cd game-deals-viewer
chmod +x *.sh
./build.sh
# t (dla AppImage)
```

**Teraz budowanie jest czyste, bez ostrzeżeń! ✅**

## 📊 Changelog v2.8.1

```
v2.8.1 (2025-02-10):
* Dodano NO_STRIP=1 w build_appimage.sh
* Naprawiono ostrzeżenia strip na Arch Linux
* Dodano dokumentację o ostrzeżeniach strip
* AppImage ~5MB większy ale bez błędów

v2.8 (2025-02-10):
+ Obsługa budowania AppImage
+ build_appimage.sh
+ APPIMAGE_BUILD.md
```

---

**Buduj AppImage bez ostrzeżeń! 🎉**
