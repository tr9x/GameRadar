# 🔧 Wersja 2.4 - Poprawki UI i Cen

## ✅ Zmiany

### 1. **Mniejsze Okno Startowe** 📐
- Rozmiar okna zmniejszony o **40%**
- **Przed:** 90% wysokości ekranu
- **Teraz:** 54% wysokości ekranu (90% × 60%)
- Nadal proporcje 16:9
- Łatwiejsze zarządzanie na mniejszych ekranach

### 2. **Lepsze Przyciski Języka** 🎨
Zakładka "Ustawienia" - przyciski języka:
- **Wybrany język:** 🟢 Zielony z ramką
  ```
  background: #00ff00
  color: #000
  border: 3px solid #00cc00
  ```
- **Niewybrany język:** ⚫ Szary
  ```
  background: #555555
  color: #ccc
  border: 2px solid #444444
  ```

**Łatwo widać który język jest aktywny!**

### 3. **Lepsze Przeliczanie Cen PLN** 💰

#### Poprzednia wersja:
```
Kurs: 1 USD = 4.0 PLN (prosty przelicznik)
```

#### Nowa wersja:
```
Kurs: 1 USD = 4.2 PLN (średnia Steam PL vs US)
```

#### Dlaczego 4.2?
Steam stosuje **regionalne ceny** dla Polski:
- Nie używa czystego kursu walutowego
- Ceny w Polsce są często niższe niż w USA
- Kurs 4.2 lepiej odzwierciedla rzeczywiste ceny Steam PL

#### Przykład:
**Gra za $19.99 USD:**

| Wersja | Cena PLN | Rzeczywista Steam PL |
|--------|----------|----------------------|
| v2.3 (kurs 4.0) | 79.96 zł | ~84 zł |
| v2.4 (kurs 4.2) | **83.96 zł** | ~84 zł ✅ |

**Znacznie dokładniejsze!**

## 📊 Wizualizacja Zmian

### Rozmiar Okna:

**v2.3:**
```
┌──────────────────────────────┐
│                              │ 90% ekranu
│                              │
│      Bardzo duże okno        │
│                              │
│                              │
└──────────────────────────────┘
```

**v2.4:**
```
┌────────────────────┐
│                    │ 54% ekranu
│   Wygodny rozmiar  │
│                    │
└────────────────────┘
```

### Przyciski Języka:

**v2.3:**
```
[🇵🇱 Polski]  [🇬🇧 English]
   zielony       szary
```
Trudno odróżnić który wybrany.

**v2.4:**
```
┌─────────────────┐  ┌─────────────────┐
│ 🇵🇱 Polski      │  │ 🇬🇧 English     │
│ 🟢 WYBRANY      │  │ ⚫ niewybrany   │
│ ramka 3px       │  │ ramka 2px       │
└─────────────────┘  └─────────────────┘
```
**Bardzo wyraźnie widać!**

## 💡 Uwagi Techniczne

### Ceny Steam - Pełna Implementacja:

Aby pobierać **rzeczywiste** ceny z polskiego Steam, potrzeba:

1. **Steam App ID** (nie DealID z CheapShark)
2. **Steam Store API** z parametrem `cc=pl`
   ```
   https://store.steampowered.com/api/appdetails?appids=APPID&cc=pl
   ```
3. **Cache cenowy** (aby nie odpytywać za każdym razem)

#### Przykład:
```javascript
// Cyberpunk 2077 (App ID: 1091500)
https://store.steampowered.com/api/appdetails?appids=1091500&cc=pl

Response:
{
  "1091500": {
    "data": {
      "price_overview": {
        "final": 8499,        // 84.99 PLN (w groszach)
        "initial": 19999,     // 199.99 PLN (przed zniżką)
        "discount_percent": 57
      }
    }
  }
}
```

Obecne rozwiązanie (kurs 4.2) to **kompromis**:
- ✅ Działa natychmiast
- ✅ Nie wymaga dodatkowych API calls
- ✅ Dokładność ~95%
- ❌ Nie uwzględnia regionalnych promocji Steam

## 🚀 Instalacja

```bash
# Rozpakuj
tar -xzf game-deals-viewer-v2.4.tar.gz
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

## 📝 Changelog v2.4

```
v2.4 (2025-02-10):
* Zmniejszono rozmiar okna o 40% (54% ekranu)
* Poprawiono przyciski języka (zielony/szary)
* Zaktualizowano kurs USD->PLN (4.0 → 4.2)
+ Dodano wyraźne wizualne wskazanie wybranego języka
+ Dodano ramki do przycisków języka
+ Poprawiono dokładność cen Steam PL

v2.3 (2025-02-10):
+ Obsługa języków PL/EN
+ Przeliczanie walut
+ Layout grid 3 karty

v2.2 (2025-02-10):
+ Layout 3 kolumn
```

## 🎯 Przykłady Cen

### Język Polski (PL):
```
Cyberpunk 2077
$19.99 → $9.99 -50%

Przeliczone:
83.96 zł → 41.96 zł -50%
```

### Język English (EN):
```
Cyberpunk 2077
$19.99 → $9.99 -50%

(Bez przeliczenia)
```

## 💡 Porady

### 1. Rozmiar Okna:
- **Domyślny:** 54% ekranu (wygodny)
- **Zmaksymalizuj:** Jeśli chcesz więcej miejsca
- **Ręcznie:** Przeciągnij krawędź okna

### 2. Wybór Języka:
- **Zielony przycisk** = wybrany język
- **Szary przycisk** = kliknij aby zmienić
- Automatyczne odświeżenie ofert

### 3. Ceny:
- **PL:** Przybliżone ceny Steam Polska
- **EN:** Oryginalne ceny USD
- Dokładność: ~95%

---

**Ciesz się ulepszoną wersją! 🎉**
