# 🔧 Poprawki Kompilacji

## ✅ Naprawione Błędy

### 1. Brak `QUrlQuery` w apimanager.cpp
**Błąd:**
```
error: aggregate 'QUrlQuery query' has incomplete type and cannot be defined
```

**Poprawka:**
Dodano brakujący include w `src/apimanager.cpp`:
```cpp
#include <QUrlQuery>
```

### 2. Konflikt typów w `qMin()`
**Błąd:**
```
error: no matching function for call to 'qMin(int, double)'
deduced conflicting types for parameter 'const T' ('int' and 'double')
```

**Poprawka:**
W `src/mainwindow.cpp` zmieniono:
```cpp
// BYŁO:
int width = qMin(800, screenGeometry.width() * 0.9);

// JEST:
int width = qMin(800, static_cast<int>(screenGeometry.width() * 0.9));
```

### 3. Segmentation Fault przy uruchomieniu
**Błąd:**
```
Naruszenie ochrony pamięci (zrzut pamięci)
```

**Przyczyna:**
`checkDependencies()` wywoływało się przed `setupUI()`, przez co `statusLabel` był `nullptr`.

**Poprawka:**
W `src/mainwindow.cpp` zmieniono kolejność w konstruktorze:
```cpp
// BYŁO:
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    checkDependencies();  // ← ZA WCZEŚNIE!
    setupUI();
    ...
}

// JEST:
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();            // ← NAJPIERW setupUI
    ...
    checkDependencies();  // ← POTEM checkDependencies
    ...
}
```

Dodatkowo zabezpieczono dostęp do `statusLabel`:
```cpp
if (!sessionType.isEmpty() && statusLabel) {
    statusLabel->setText(QString("Sesja: %1").arg(sessionType.toUpper()));
}
```

## 🚀 Jak Użyć Poprawionych Plików

### Opcja 1: Pobierz nowe archiwum (ZALECANE)
```bash
# Rozpakuj game-deals-viewer-fixed.tar.gz
tar -xzf game-deals-viewer-fixed.tar.gz
cd game-deals-viewer
chmod +x *.sh
./build.sh
./run.sh
```

### Opcja 2: Popraw istniejące pliki ręcznie

#### Plik: `src/apimanager.cpp`
Na początku pliku, po linii:
```cpp
#include <QUrl>
```

Dodaj:
```cpp
#include <QUrlQuery>
```

#### Plik: `src/mainwindow.cpp` - Poprawka 1
Znajdź linię 43:
```cpp
int width = qMin(800, screenGeometry.width() * 0.9);
```

Zamień na:
```cpp
int width = qMin(800, static_cast<int>(screenGeometry.width() * 0.9));
```

#### Plik: `src/mainwindow.cpp` - Poprawka 2
W konstruktorze `MainWindow::MainWindow()` zamień kolejność:

PRZED:
```cpp
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    checkDependencies();
    setupUI();
```

PO:
```cpp
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    // ... kod ...
    checkDependencies();
```

#### Plik: `src/mainwindow.cpp` - Poprawka 3
W funkcji `checkDependencies()` znajdź:
```cpp
if (!sessionType.isEmpty()) {
    statusLabel->setText(QString("Sesja: %1").arg(sessionType.toUpper()));
}
```

Zamień na:
```cpp
if (!sessionType.isEmpty() && statusLabel) {
    statusLabel->setText(QString("Sesja: %1").arg(sessionType.toUpper()));
}
```

## ✅ Teraz Skompiluj

```bash
chmod +x *.sh
rm -rf build
./build.sh
./run.sh
```

Powinno działać bez błędów! 🎉

---

**Wszystkie błędy naprawione. Program gotowy do użycia!**
