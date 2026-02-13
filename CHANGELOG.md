# 🎉 Wersja 2.0 - Co Nowego?

## ✨ Nowe Funkcje

### 1. 🎮 Wsparcie dla GOG.com
- Program teraz sprawdza również **darmowe gry na GOG.com**
- Automatyczne wykrywanie aktywnych giveaway
- Dodatkowa karta w interfejsie z ofertą GOG

### 2. 💖 Zakładka "Wesprzyj"
- Nowa zakładka z informacjami o autorze
- Możliwość wsparcia projektu
- Kopiowanie numeru konta jednym kliknięciem

### 3. 🎨 Ulepszone Kolorowanie
Każda platforma ma teraz swój unikalny kolor badge:
- **Steam** - ciemny niebieski (#1b2838)
- **Epic Games** - jasny niebieski (#0078f2)
- **GOG** - fioletowy (#86328a)

## 📊 Szczegóły Techniczne

### Nowe Pliki/Zmiany:
- `src/apimanager.h` - dodano `fetchGOGDeals()`, `parseGOGResponse()`
- `src/apimanager.cpp` - implementacja GOG API
- `src/mainwindow.h` - dodano `QTabWidget`, `setupSupportTab()`
- `src/mainwindow.cpp` - zakładki, strona wsparcia
- `src/dealcard.cpp` - warunkowe kolory platform

### API GOG:
```
Endpoint: https://www.gog.com/giveaway
Metoda: Parsowanie HTML (brak publicznego JSON API)
Wykrywanie: Szukanie słów "giveaway", "claim", "free"
```

## 👨‍💻 Autor

**Z3[0x30]** - gdzie **[i]** są wyświetlane na czerwono

## 💰 Wsparcie Projektu

**Numer konta:**
```
15 1050 1243 1000 0090 6374 2739
ING Bank Śląski
```

## 🚀 Jak Zaktualizować?

### Jeśli masz starą wersję:
```bash
# Usuń starą wersję
rm -rf game-deals-viewer

# Rozpakuj nową
tar -xzf game-deals-viewer-v2.tar.gz
cd game-deals-viewer
chmod +x *.sh

# Usuń stary build
rm -rf build

# Kompiluj
./build.sh

# Uruchom
./run.sh
```

### Pierwsza instalacja:
```bash
tar -xzf game-deals-viewer-v2.tar.gz
cd game-deals-viewer
chmod +x *.sh
./build.sh
./run.sh
```

## 📸 Co Zobaczysz?

### Zakładka "Oferty":
- Steam promocje (niebieski badge)
- Epic Games darmowe gry (jasnoniebieski badge)
- GOG darmowe gry (fioletowy badge)

### Zakładka "Wesprzyj":
- Informacje o programie
- Autor: **Z3<span style="color: red">[</span>0x30<span style="color: red">]</span>**
- Numer konta ING Bank Śląski
- Przycisk "Kopiuj numer konta"

## 🔧 Naprawione Błędy z v1.0

✅ Segmentation fault - naprawiony  
✅ Brak QUrlQuery - dodany include  
✅ Konflikt typów qMin() - rzutowanie static_cast  

## 📝 Pełna Lista Zmian

```
v2.0 (2025-02-09):
+ Dodano wsparcie GOG.com
+ Dodano zakładkę "Wesprzyj"
+ Kolorowe badge dla platform
+ Przycisk kopiowania numeru konta
+ Ulepszona dokumentacja
* Naprawiono segfault z v1.0
* Poprawiono typy w qMin()
* Dodano wszystkie brakujące includes

v1.0 (2025-02-09):
+ Pierwsza wersja
+ Steam promocje
+ Epic Games darmowe gry
+ Wsparcie Wayland
```

## 💡 Planowane Funkcje (v3.0)

- [ ] Humble Bundle deals
- [ ] Green Man Gaming
- [ ] Powiadomienia systemowe
- [ ] Wishlist z alertami
- [ ] Historia cen
- [ ] Filtrowanie ofert
- [ ] Sortowanie po cenie/zniżce
- [ ] Eksport do pliku

---

**Dziękuję za korzystanie z programu! 🎮**

*Jeśli podoba Ci się program, rozważ wsparcie projektu!* 💖
