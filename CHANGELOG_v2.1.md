# 🔧 Wersja 2.1 - Poprawki

## ✅ Co Naprawiono?

### 1. 🐛 Błąd GOG API 404
**Problem:**
```
Error transferring https://www.gog.com/giveaway - server replied: 404
```

**Rozwiązanie:**
- Zmieniono endpoint z `/giveaway` na oficjalne GOG Catalog API
- Nowy endpoint: `https://catalog.gog.com/v1/catalog?price=free`
- Parser zmieniony z HTML na JSON
- Dodano fallback URL dla produktów

### 2. 🏷️ Zmiana Nazwy Programu
- **Stara nazwa:** Game Deals Viewer
- **Nowa nazwa:** **GameRadar**
- Tytuł okna: "🎮 GameRadar - Steam, Epic & GOG Deals"

### 3. 💰 Zakładka Wesprzyj - Dodane Informacje
Dodano szczegóły przelewu:
- **Odbiorca:** Zero
- **Tytuł:** GameRadar
- **Numer konta:** 15 1050 1243 1000 0090 6374 2739
- **Bank:** ING Bank Śląski

### 4. 🔗 Poprawka Epic Games URL
- Dodano fallback URLs jeśli `productSlug` jest pusty
- Próba użycia `catalogNs` lub `id`
- Ostateczny fallback: strona darmowych gier Epic
- Dodano debug logi dla diagnostyki

## 🚀 Jak Zaktualizować?

```bash
# Usuń starą wersję
rm -rf game-deals-viewer

# Rozpakuj nową
tar -xzf game-deals-viewer-v2.1.tar.gz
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

## 📊 Szczegóły Techniczne

### GOG API - Nowy Endpoint:
```
URL: https://catalog.gog.com/v1/catalog
Parametry:
  - price=free (tylko darmowe gry)
  - limit=5
  - order=desc:trending

Format odpowiedzi: JSON
{
  "products": [
    {
      "title": "Nazwa gry",
      "slug": "nazwa-gry",
      "price": { "final": "0" },
      "image": { ... }
    }
  ]
}
```

### Epic Games URL - Strategia Fallback:
1. Próba: `productSlug` → `/store/pl/p/{slug}`
2. Próba: `catalogNs` → `/store/pl/p/{catalogNs}`
3. Próba: `id` → `/store/pl/product/{id}`
4. Fallback: `/store/pl/free-games`

## 🐞 Debug

Jeśli Epic Games nadal nie otwiera się, sprawdź logi:
```bash
./run.sh 2>&1 | grep "Otwieranie URL"
```

Zobaczysz:
```
Otwieranie URL: https://www.epicgames.com/store/pl/p/...
```

## ✅ Testowanie

Po uruchomieniu programu:

1. **Sprawdź zakładkę Oferty:**
   - Powinny być oferty Steam (niebieski badge)
   - Epic Games (jasnoniebieski badge)
   - GOG (fioletowy badge) - jeśli są darmowe gry

2. **Sprawdź zakładkę Wesprzyj:**
   - Odbiorca: Zero
   - Tytuł: GameRadar
   - Numer konta widoczny
   - Przycisk "Kopiuj numer konta" działa

3. **Kliknij "Otwórz w przeglądarce":**
   - Steam → otwiera się CheapShark redirect
   - Epic Games → otwiera się Epic Games Store
   - GOG → otwiera się strona produktu GOG

## 📝 Changelog v2.1

```
v2.1 (2025-02-10):
* Naprawiono błąd 404 GOG API (zmiana endpointu)
* Zmieniono nazwę na GameRadar
* Dodano odbiorcę i tytuł przelewu w zakładce Wesprzyj
* Poprawiono fallback URL dla Epic Games
* Dodano debug logi dla URL
* Zmieniono parser GOG z HTML na JSON

v2.0 (2025-02-09):
+ Dodano wsparcie GOG.com
+ Dodano zakładkę "Wesprzyj"
+ Kolorowe badge dla platform
+ Przycisk kopiowania numeru konta
```

---

**Wszystko powinno teraz działać poprawnie! 🎉**
