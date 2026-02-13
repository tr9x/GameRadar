#include "mainwindow.h"
#include <QApplication>
#include <QDebug>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    // Wymuś Wayland jeśli dostępny
    qputenv("QT_QPA_PLATFORM", "wayland");
    
    QApplication app(argc, argv);
    
    // Informacje o aplikacji
    app.setApplicationName("GameRadar");
    app.setApplicationVersion("2.0");
    app.setOrganizationName("GameRadar");
    
    // Ustaw styl Fusion dla spójnego wyglądu
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Informacje debugowe
    qDebug() << "=== GameRadar ===";
    qDebug() << "Qt Version:" << qVersion();
    qDebug() << "Platform:" << QApplication::platformName();
    
    // Sprawdź czy działa na Wayland
    if (QApplication::platformName() == "wayland") {
        qDebug() << "✅ Uruchomiono na Wayland";
    } else if (QApplication::platformName() == "xcb") {
        qDebug() << "⚠️  Uruchomiono na X11 (fallback)";
    } else {
        qDebug() << "ℹ️  Platforma:" << QApplication::platformName();
    }
    
    // Utwórz i pokaż główne okno
    MainWindow window;
    window.show();
    
    return app.exec();
}
