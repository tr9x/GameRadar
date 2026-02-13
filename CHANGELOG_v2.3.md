# 🌍 Wersja 2.3 - Obsługa Języków!

## ✨ Główne Zmiany

### 1. **Obsługa 2 Języków** 🇵🇱🇬🇧
- **Polski (PL)**
- **English (EN)**
- Pełne tłumaczenie całego interfejsu
- Przycisk zmiany języka w zakładce "Ustawienia"

### 2. **Automatyczne Przeliczanie Walut** 💱
- **Polski:** Ceny w **zł** (PLN)
- **English:** Ceny w **$** (USD)
- Kurs: 1 USD = 4.0 PLN (można dostosować)

### 3. **Nowy Layout - Grid 3x?** 📐
- **3 karty obok siebie** w każdym rzędzie
- Automatyczne przewijanie w dół
- Grupowanie po platformach (Steam → Epic → GOG)
- Sortowanie: darmowe → przecenione

### 4. **Proporcje 16:9** 🖥️
- Okno dostosowane do proporcji 16:9
- Maksymalne wykorzystanie przestrzeni
- Responsywne dopasowanie do rozmiaru ekranu

### 5. **Zakładka Ustawienia** ⚙️
Nowa zakładka z opcjami:
- Wybór języka (PL/EN)
- Informacja o walucie
- Informacja o konieczności odświeżenia

## 📊 Nowy Układ

```
┌───────────────────────────────────────────────────┐
│          🎮 GameRadar                             │
├───────────────────────────────────────────────────┤
│ Tab: Oferty | Wesprzyj | Ustawienia               │
├───────────────────────────────────────────────────┤
│                                                    │
│ 🎮 STEAM ──────────────────────────────────────── │
│ ┌────────┐  ┌────────┐  ┌────────┐              │
│ │ Gra 1  │  │ Gra 2  │  │ Gra 3  │              │
│ │ FREE   │  │ -70%   │  │ -50%   │              │
│ └────────┘  └────────┘  └────────┘              │
│                                                    │
│ 🎮 EPIC GAMES ────────────────────────────────── │
│ ┌────────┐  ┌────────┐                          │
│ │ Gra 4  │  │ Gra 5  │                          │
│ │ FREE   │  │ FREE   │                          │
│ └────────┘  └────────┘                          │
│                                                    │
│ 🎮 GOG ───────────────────────────────────────── │
│ ┌────────┐                                       │
│ │ Gra 6  │                                       │
│ │ FREE   │                                       │
│ └────────┘                                       │
└───────────────────────────────────────────────────┘
```

## 🔧 Jak Działa Zmiana Języka?

### Krok 1: Otwórz zakładkę "⚙️ Ustawienia"

### Krok 2: Wybierz język
- **🇵🇱 Polski**
- **🇬🇧 English**

### Krok 3: Interfejs się zaktualizuje
- Wszystkie teksty zmienią język
- Ceny automatycznie przeliczone
- Oferty odświeżone

## 💱 Przeliczanie Walut

### Przykład:
**Cena w USD:** $19.99

**Polski (PL):**
```
79.96 zł
```

**English (EN):**
```
$19.99
```

## 🌐 Tłumaczenia

### Przykładowe teksty:

| Klucz | Polski | English |
|-------|--------|---------|
| `header` | 🎮 Promocje i Darmowe Gry | 🎮 Deals & Free Games |
| `refresh` | 🔄 Odśwież | 🔄 Refresh |
| `free` | DARMOWA | FREE |
| `open_browser` | 🌐 Otwórz | 🌐 Open |
| `found_deals` | ✅ Znaleziono %1 ofert | ✅ Found %1 deals |

## 📱 Responsywność

### Proporcje okna:
- **Wysokość:** 90% ekranu
- **Szerokość:** Wysokość × 16/9
- **Fallback:** Maksymalnie 95% szerokości ekranu

### Layout grid:
- **3 kolumny** stałe
- **Automatyczne wiersze** (tyle ile potrzeba)
- **Odstępy:** 15px między kartami

## 🚀 Instalacja

```bash
# Rozpakuj
tar -xzf game-deals-viewer-v2.3.tar.gz
cd game-deals-viewer

# Nadaj uprawnienia
chmod +x *.sh

# Usuń stary build
rm -rf build

# Kompiluj
./build.sh

# Uruchom
./run.sh
```

## 📝 Nowe Pliki

- `src/translator.h` - Nagłówek systemu tłumaczeń
- `src/translator.cpp` - Implementacja tłumaczeń PL/EN

## 🔄 Zmiany w Istniejących Plikach

### `CMakeLists.txt`:
- Dodano `translator.cpp` i `translator.h`

### `mainwindow.h`:
- Dodano `QGridLayout *dealsLayout`
- Usunięto kolumny (steamColumn, epicColumn, gogColumn)
- Dodano `void setupSettingsTab()`
- Dodano `void onLanguageChanged()`
- Dodano `void updateUI()`

### `mainwindow.cpp`:
- Proporcje 16:9
- Grid layout zamiast kolumn
- Zakładka "Ustawienia"
- Wszystkie teksty przez `Translator::instance().tr()`
- Sortowanie: Steam → Epic → GOG

### `dealcard.cpp`:
- Przeliczanie walut
- Tłumaczenie "FREE" / "DARMOWA"
- Tłumaczenie przycisku "Otwórz"

## 📊 Changelog v2.3

```
v2.3 (2025-02-10):
+ Obsługa języków: Polski i English
+ Automatyczne przeliczanie walut (zł/$ )
+ Zakładka "Ustawienia" z wyborem języka
+ Nowy layout grid 3 karty w rzędzie
+ Proporcje okna 16:9
+ Nagłówki platform (Steam/Epic/GOG)
+ Sortowanie platform: Steam → Epic → GOG
* Przeprojektowano układ z kolumn na grid
* Wszystkie teksty tłumaczone

v2.2 (2025-02-10):
+ Layout 3 kolumn
+ Sekcje darmowe/przecenione

v2.1 (2025-02-10):
* Naprawiono GOG API 404
* Zmieniono nazwę na GameRadar
```

## 💡 Wskazówki

### Zmiana języka:
1. Otwórz "⚙️ Ustawienia"
2. Kliknij 🇵🇱 Polski lub 🇬🇧 English
3. Oferty automatycznie się odświeżą

### Ceny:
- **Polski:** Wszystkie ceny × 4.0 (kurs USD→PLN)
- **English:** Ceny oryginalne w USD

### Layout:
- **3 karty obok siebie** - przewijaj w dół
- **Nagłówki platform** - łatwa nawigacja
- **Sortowanie** - darmowe zawsze na górze

---

**Ciesz się wielojęzycznym interfejsem! 🌍**
