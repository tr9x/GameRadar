# 🎮 Wersja 2.6 - Więcej Ofert!

## ✨ Nowe Funkcje

### 1. **Znacznie Więcej Ofert Steam** 🎯

#### Poprzednio (v2.5):
```
10 ofert Steam (top zniżki)
```

#### Teraz (v2.6):
```
70 ofert Steam! (7 × 10)

Podzielone na przedziały:
• 10 gier z zniżką 90-100%
• 10 gier z zniżką 80-89%
• 10 gier z zniżką 70-79%
• 10 gier z zniżką 60-69%
• 10 gier z zniżką 50-59%
• 10 gier z zniżką 40-49%
• 10 gier z zniżką 30-39%

Razem: 70 gier!
```

**7x więcej ofert Steam! 🚀**

### 2. **Wyróżnione Zniżki Epic Games** 🏷️

#### Poprzednio (v2.5):
```
Epic Games: Tylko darmowe gry
```

#### Teraz (v2.6):
```
Epic Games:
✅ Darmowe gry (free weekly)
✅ Wyróżnione zniżki (>30% off)

Do 10 dodatkowych gier Epic na zniżce!
```

**Teraz widzisz też płatne zniżki Epic! 💰**

## 📊 Porównanie Liczby Ofert

| Wersja | Steam | Epic Free | Epic Sales | GOG | **RAZEM** |
|--------|-------|-----------|------------|-----|-----------|
| v2.5 | 10 | ~3 | 0 | 0 | **~13** |
| v2.6 | **70** | ~3 | **~10** | 0 | **~83** |

**Ponad 6x więcej ofert! 🎉**

## 🎯 Jak Działają Przedziały Steam?

Program wykonuje **7 osobnych zapytań** do CheapShark API:

```javascript
// Zapytanie 1: Top 10 gier 90-100% off
fetchSteamDealsByDiscount(90, 100, 10);

// Zapytanie 2: Top 10 gier 80-89% off
fetchSteamDealsByDiscount(80, 89, 10);

// ... itd ...

// Zapytanie 7: Top 10 gier 30-39% off
fetchSteamDealsByDiscount(30, 39, 10);
```

**Wynik:**
- Różnorodność ofert
- Od najlepszych zniżek do przyzwoitych
- Łącznie 70 gier do wyboru

## 🏷️ Epic Games Wyróżnione Zniżki

### Co to są wyróżnione zniżki?
To gry na Epic Games Store, które:
- **Nie są darmowe** (to jest oddzielna kategoria)
- Mają **zniżkę >30%**
- Są **aktywnie promowane** przez Epic

### Przykłady:
```
Red Dead Redemption 2
199.99 PLN → 99.99 PLN -50%

Control Ultimate Edition
139.99 PLN → 55.99 PLN -60%

Metro Exodus
129.99 PLN → 38.99 PLN -70%
```

### Skąd pobierane?
```
API: store-site-backend-static.ak.epicgames.com
Endpoint: /freeGamesPromotions
Filtr: discount > 30%
Limit: 10 gier
```

## 📐 Layout

Oferty nadal wyświetlane **3 w rzędzie**, sortowane:

```
┌──────────────────────────────────────┐
│ 🎮 STEAM ───────────────────────────│
│ [Gra 90%] [Gra 88%] [Gra 85%]      │
│ [Gra 82%] [Gra 75%] [Gra 71%]      │
│ [Gra 68%] [Gra 65%] [Gra 62%]      │
│ ... (70 gier total)                 │
│                                      │
│ 🎮 EPIC GAMES ──────────────────────│
│ [FREE 1] [FREE 2] [FREE 3]          │
│ [Sale 1] [Sale 2] [Sale 3]          │
│ ... (13 gier total)                 │
└──────────────────────────────────────┘
```

## 🔄 Wydajność

### Czas Ładowania:
```
v2.5: 1-2 sekundy (2 API calls)
v2.6: 3-5 sekund (9 API calls)
```

Dłużej, ale **znacznie więcej treści**! 📈

### Zużycie Pamięci:
```
v2.5: ~13 kart × 50KB = ~650KB
v2.6: ~83 karty × 50KB = ~4MB
```

Nadal bardzo mało! ✅

## 🛠️ Zmiany Techniczne

### apimanager.h:
```cpp
// Nowa metoda
void fetchSteamDealsByDiscount(int min, int max, int limit);
void fetchEpicSales();

// Nowy slot
void onEpicSalesReceived();

// Nowy parser
QList<DealInfo> parseEpicSalesResponse(const QByteArray &data);
```

### apimanager.cpp:
```cpp
void APIManager::fetchDeals() {
    pendingRequests = 9; // 7 Steam + 2 Epic
    
    // Steam - 7 przedziałów
    fetchSteamDealsByDiscount(90, 100, 10);
    fetchSteamDealsByDiscount(80, 89, 10);
    // ... etc ...
    
    // Epic - 2 kategorie
    fetchEpicDeals();  // Darmowe
    fetchEpicSales();  // Zniżki
}

void fetchSteamDealsByDiscount(int min, int max, int limit) {
    // CheapShark API z limitami
    // Lokalnie filtrujemy po zniżce
}

QList<DealInfo> parseEpicSalesResponse() {
    // Parsuj price.totalPrice.discount
    // Tylko >30% zniżki
    // Max 10 gier
}
```

## 📊 Statystyki

### Poprzednio (v2.5):
```
Źródła danych: 2
- Steam (CheapShark): 1 zapytanie
- Epic (Free): 1 zapytanie

Średnio ofert: ~13
```

### Teraz (v2.6):
```
Źródła danych: 2
- Steam (CheapShark): 7 zapytań
- Epic (Free + Sales): 2 zapytania

Średnio ofert: ~83
```

**+538% więcej ofert! 📈**

## 🚀 Instalacja

```bash
# Rozpakuj
tar -xzf game-deals-viewer-v2.6.tar.gz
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

## 📝 Changelog v2.6

```
v2.6 (2025-02-10):
+ 70 ofert Steam (7 przedziałów zniżek 30-100%)
+ Wyróżnione zniżki Epic Games (>30% off)
+ fetchSteamDealsByDiscount() z przedziałami
+ fetchEpicSales() dla płatnych zniżek Epic
+ parseEpicSalesResponse() parser
* Zwiększono pendingRequests do 9
* Usunięto GOG (nie działało dobrze)
+ 7x więcej ofert Steam
+ 2x więcej ofert Epic

v2.5 (2025-02-10):
+ Prawdziwe ceny Steam PL z API
* Naprawiono wybór języka

v2.4 (2025-02-10):
* Mniejsze okno
* Lepsze przyciski języka
```

## 💡 Przykłady Ofert

### Steam 90-100% off:
```
Game Dev Tycoon
$9.99 → $0.99 -90%

Plague Inc: Evolved
$14.99 → $1.49 -90%
```

### Steam 70-79% off:
```
Cyberpunk 2077
$59.99 → $17.99 -70%

Metro Exodus
$39.99 → $9.99 -75%
```

### Epic Sales:
```
Red Dead Redemption 2
$59.99 → $29.99 -50%

Borderlands 3
$59.99 → $14.99 -75%
```

## 🎯 Podsumowanie

### Co Zyskałeś:
✅ **70 ofert Steam** zamiast 10  
✅ **Wyróżnione zniżki Epic** (płatne)  
✅ **Różnorodność** - od 30% do 100% zniżki  
✅ **Więcej wyboru** - ponad 6x więcej gier  

### Co się nie zmieniło:
✅ **Prawdziwe ceny Steam PL** nadal działają  
✅ **Wybór języka PL/EN** nadal działa  
✅ **Layout 3 w rzędzie** bez zmian  
✅ **Auto-odświeżanie** nadal co 30 min  

---

**Ciesz się ogromnym wyborem gier! 🎮**
