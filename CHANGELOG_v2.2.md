# 🎨 Wersja 2.2 - Nowy Layout!

## ✨ Zmiany w Wyglądzie

### 1. **Szersze Okno - 3 Kolumny** 📐
- Szerokość okna: **1400px** (lub 95% szerokości ekranu)
- Layout zmieniony z pionowego na **3 kolumny obok siebie**
- Każda platforma (Steam, Epic, GOG) ma **własną kolumnę**

### 2. **Nagłówki Platform** 🎮
Każda kolumna ma kolorowy nagłówek:
- **STEAM** - ciemny niebieski (#1b2838)
- **EPIC GAMES** - jasny niebieski (#0078f2)
- **GOG** - fioletowy (#86328a)

### 3. **Sekcje: Darmowe vs Przecenione** 🎁💰
W każdej kolumnie oferty są podzielone na:
- **🎁 DARMOWE** (zielony nagłówek) - gry całkowicie za darmo
- **💰 PRZECENIONE** (czerwony nagłówek) - gry w promocji

### 4. **Automatyczne Sortowanie** ⬆️
Oferty są sortowane:
1. **Najpierw**: Gry darmowe (`isFree = true`)
2. **Potem**: Gry przecenione (sortowane po % zniżki)

### 5. **Kompaktowe Karty** 📦
Karty ofert przeprojektowane dla 3 kolumn:
- **Layout pionowy** zamiast poziomego
- Mniejszy obrazek: 150x84px
- Krótszy opis (max 40px)
- Mniejszy przycisk: "🌐 Otwórz"
- Rozmiar karty: 320px wysokości

## 📊 Schemat Layoutu

```
┌─────────────────────────────────────────────────────────────┐
│  🎮 GameRadar - Steam, Epic & GOG Deals                     │
├─────────────────────────────────────────────────────────────┤
│  [🔄 Odśwież]                                               │
│  ✅ Znaleziono 15 ofert (Steam: 10, Epic: 3, GOG: 2)       │
│                                                              │
│  ┌──────────────┬──────────────┬──────────────┐            │
│  │ 🎮 STEAM     │ 🎮 EPIC      │ 🎮 GOG       │            │
│  ├──────────────┼──────────────┼──────────────┤            │
│  │              │              │              │            │
│  │ 🎁 DARMOWE   │ 🎁 DARMOWE   │ 🎁 DARMOWE   │            │
│  │ [Karta 1]    │ [Karta 1]    │ [Karta 1]    │            │
│  │              │              │              │            │
│  │ 💰 PRZECENIO │ 💰 PRZECENIO │              │            │
│  │ [Karta 2]    │ [Karta 2]    │              │            │
│  │ [Karta 3]    │              │              │            │
│  │ [Karta 4]    │              │              │            │
│  │ ...          │              │              │            │
│  └──────────────┴──────────────┴──────────────┘            │
└─────────────────────────────────────────────────────────────┘
```

## 🎯 Przykładowa Karta (Pionowy Layout)

```
┌─────────────────┐
│   [Obrazek]     │  150x84px
│   150x84        │
├─────────────────┤
│ Cyberpunk 2077  │  Tytuł (12pt)
│                 │
│ [🎮 STEAM]      │  Badge
│                 │
│ Futurystyczna   │  Opis (max 2 linie)
│ gra RPG...      │
│                 │
│ $59.99          │  Ceny
│ $17.99 -70%     │
│                 │
│ [🌐 Otwórz]     │  Przycisk
└─────────────────┘
```

## 🔄 Status Bar

Nowy format statusu:
```
✅ Znaleziono 15 ofert (Steam: 10, Epic: 3, GOG: 2)
```

Pokazuje liczbę ofert z każdej platformy osobno.

## 📱 Responsywność

- **Min. szerokość okna:** 1400px (lub 95% ekranu)
- **Min. wysokość okna:** 85% wysokości ekranu
- **Kolumny:** Równej szerokości (1/3 każda)
- **Scroll:** Pionowy dla całego kontenera

## 🚀 Jak Zaktualizować?

```bash
# Usuń starą wersję
rm -rf game-deals-viewer

# Rozpakuj nową
tar -xzf game-deals-viewer-v2.2.tar.gz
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

## 🎨 Kolory Sekcji

### Nagłówki "DARMOWE":
```css
background: #00ff00 (jasny zielony)
color: #000 (czarny tekst)
```

### Nagłówki "PRZECENIONE":
```css
background: #e94560 (czerwony/różowy)
color: white
```

## 📊 Zmiany w Kodzie

### mainwindow.h:
- Dodano `QHBoxLayout *dealsLayout`
- Dodano 3 kolumny: `steamColumn`, `epicColumn`, `gogColumn`
- Dodano 3 layouty: `steamLayout`, `epicLayout`, `gogLayout`

### mainwindow.cpp:
- Szerokość: `qMin(1400, ...)`
- `setupUI()` - tworzy 3 kolumny z nagłówkami
- `onDealsReceived()` - sortuje i grupuje oferty
- Sekcje "DARMOWE" i "PRZECENIONE"

### dealcard.cpp:
- Layout zmieniony na `QVBoxLayout`
- Obrazek: 150x84px (mniejszy)
- Tytuł: 12pt (mniejszy)
- Opis: max 40px wysokości
- Karta: 320px wysokości, max 400px szerokości

## 📝 Changelog v2.2

```
v2.2 (2025-02-10):
+ Nowy layout 3 kolumn (Steam | Epic | GOG)
+ Szersze okno (1400px)
+ Nagłówki platform z kolorami
+ Sekcje "DARMOWE" i "PRZECENIONE"
+ Automatyczne sortowanie (darmowe → przecenione)
+ Kompaktowe karty pionowe
+ Status z podziałem na platformy
* Przeprojektowano układ kart
* Zmniejszono rozmiar obrazków

v2.1 (2025-02-10):
* Naprawiono błąd 404 GOG API
* Zmieniono nazwę na GameRadar
* Dodano szczegóły przelewu

v2.0 (2025-02-09):
+ Wsparcie GOG.com
+ Zakładka "Wesprzyj"
+ Kolorowe badge
```

---

**Program teraz wygląda znacznie bardziej profesjonalnie! 🎉**

## 💡 Wskazówki Użytkowania

1. **Jeśli masz mały ekran:**
   - Program automatycznie dostosuje się do 95% szerokości
   - Możesz zmaksymalizować okno dla lepszego widoku

2. **Jeśli kolumna jest pusta:**
   - Zobaczysz napis "Brak ofert"
   - To normalne, nie wszystkie platformy zawsze mają oferty

3. **Sortowanie działa automatycznie:**
   - Nie musisz nic robić
   - Darmowe gry zawsze na górze każdej kolumny

---

**Ciesz się nowym layoutem! 🎮**
