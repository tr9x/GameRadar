cmake_minimum_required(VERSION 3.16)
project(GameDealsViewer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Znajdź Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

# Znajdź libcurl
find_package(CURL REQUIRED)

# Pliki źródłowe
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/apimanager.cpp
    src/dealcard.cpp
    src/translator.cpp
)

set(HEADERS
    src/mainwindow.h
    src/apimanager.h
    src/dealcard.h
    src/translator.h
)

# Tworzenie wykonywalnegopliku
add_executable(GameDealsViewer ${SOURCES} ${HEADERS})

# Linkowanie bibliotek
target_link_libraries(GameDealsViewer
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    CURL::libcurl
)

# Instalacja
install(TARGETS GameDealsViewer
    RUNTIME DESTINATION bin
)

# Instalacja pliku desktop dla Flatpak/systemu
install(FILES io.github.gameradar.GameRadar.desktop
    DESTINATION share/applications
    RENAME gameradar.desktop
)

# Instalacja ikony
install(FILES io.github.gameradar.GameRadar.svg
    DESTINATION share/icons/hicolor/scalable/apps
)
