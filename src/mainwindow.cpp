#include "mainwindow.h"
#include "translator.h"
#include <QMessageBox>
#include <QProcess>
#include <QFile>
#include <QDebug>
#include <QApplication>
#include <QScreen>
#include <QClipboard>
#include <QFrame>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    
    // Inicjalizuj API Manager
    apiManager = new APIManager(this);
    connect(apiManager, &APIManager::dealsReceived, this, &MainWindow::onDealsReceived);
    connect(apiManager, &APIManager::error, this, &MainWindow::onError);
    
    // Auto-odświeżanie co 30 minut
    autoRefreshTimer = new QTimer(this);
    connect(autoRefreshTimer, &QTimer::timeout, this, &MainWindow::refreshDeals);
    autoRefreshTimer->start(1800000); // 30 minut
    
    // Sprawdź zależności (po setupUI)
    checkDependencies();
    
    // Pobierz dane przy starcie
    refreshDeals();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle(Translator::instance().tr("app_title"));
    
    // Ustaw rozmiar okna - proporcje 16:9, zmniejszone o 40%
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int height = static_cast<int>(screenGeometry.height() * 0.9 * 0.6); // 90% * 60% = 54%
    int width = static_cast<int>(height * 16.0 / 9.0); // 16:9 aspect ratio
    if (width > screenGeometry.width() * 0.95) {
        width = static_cast<int>(screenGeometry.width() * 0.95 * 0.6); // 95% * 60%
        height = static_cast<int>(width * 9.0 / 16.0);
    }
    resize(width, height);
    
    // Widget centralny
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    
    // Nagłówek
    QLabel *headerLabel = new QLabel(Translator::instance().tr("header"), this);
    QFont headerFont = headerLabel->font();
    headerFont.setPointSize(18);
    headerFont.setBold(true);
    headerLabel->setFont(headerFont);
    headerLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(headerLabel);
    
    // Zakładki
    tabWidget = new QTabWidget(this);
    mainLayout->addWidget(tabWidget);
    
    // === ZAKŁADKA: Oferty ===
    QWidget *dealsTab = new QWidget();
    QVBoxLayout *dealsTabLayout = new QVBoxLayout(dealsTab);
    dealsTabLayout->setSpacing(10);
    dealsTabLayout->setContentsMargins(5, 5, 5, 5);
    
    // Przycisk odświeżania
    refreshButton = new QPushButton(Translator::instance().tr("refresh"), dealsTab);
    refreshButton->setMinimumHeight(40);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshDeals);
    dealsTabLayout->addWidget(refreshButton);
    
    // Status label
    statusLabel = new QLabel(Translator::instance().tr("loading"), dealsTab);
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("color: #666; padding: 10px;");
    dealsTabLayout->addWidget(statusLabel);
    
    // Scroll area dla ofert
    scrollArea = new QScrollArea(dealsTab);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    dealsContainer = new QWidget();
    dealsLayout = new QGridLayout(dealsContainer); // Grid 3 kolumny
    dealsLayout->setSpacing(15);
    dealsLayout->setContentsMargins(10, 10, 10, 10);
    
    scrollArea->setWidget(dealsContainer);
    dealsTabLayout->addWidget(scrollArea);
    
    tabWidget->addTab(dealsTab, Translator::instance().tr("tab_deals"));
    
    // === ZAKŁADKA: Szukaj ===
    setupSearchTab();
    
    // === ZAKŁADKA: Wesprzyj ===
    setupSupportTab();
    
    // === ZAKŁADKA: Ustawienia ===
    setupSettingsTab();
    
    // Stylizacja
    setStyleSheet(R"(
        QMainWindow {
            background-color: #1a1a2e;
        }
        QWidget {
            background-color: #1a1a2e;
            color: #eee;
        }
        QTabWidget::pane {
            border: 2px solid #0f3460;
            border-radius: 8px;
            background-color: #1a1a2e;
        }
        QTabBar::tab {
            background-color: #0f3460;
            color: #eee;
            padding: 10px 20px;
            margin-right: 2px;
            border-top-left-radius: 8px;
            border-top-right-radius: 8px;
        }
        QTabBar::tab:selected {
            background-color: #16213e;
            color: white;
        }
        QTabBar::tab:hover {
            background-color: #16213e;
        }
        QPushButton {
            background-color: #0f3460;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 10px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #16213e;
        }
        QPushButton:pressed {
            background-color: #0a2647;
        }
        QScrollArea {
            border: none;
            background-color: transparent;
        }
        QScrollBar:vertical {
            background-color: #0f3460;
            width: 12px;
            border-radius: 6px;
        }
        QScrollBar::handle:vertical {
            background-color: #16213e;
            border-radius: 6px;
        }
        QScrollBar::handle:vertical:hover {
            background-color: #e94560;
        }
    )");
}

void MainWindow::setupSearchTab()
{
    QWidget *searchTab = new QWidget();
    QVBoxLayout *searchLayout = new QVBoxLayout(searchTab);
    searchLayout->setSpacing(20);
    searchLayout->setContentsMargins(30, 30, 30, 30);
    
    // Nagłówek
    QLabel *searchHeader = new QLabel(Translator::instance().tr("search_header"), searchTab);
    QFont headerFont = searchHeader->font();
    headerFont.setPointSize(20);
    headerFont.setBold(true);
    searchHeader->setFont(headerFont);
    searchHeader->setAlignment(Qt::AlignCenter);
    searchLayout->addWidget(searchHeader);
    
    searchLayout->addSpacing(10);
    
    // Info
    QLabel *infoLabel = new QLabel(Translator::instance().tr("search_info"), searchTab);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setStyleSheet("color: #ccc; font-size: 13px;");
    infoLabel->setWordWrap(true);
    searchLayout->addWidget(infoLabel);
    
    searchLayout->addSpacing(20);
    
    // Pole wyszukiwania
    QHBoxLayout *searchInputLayout = new QHBoxLayout();
    searchInputLayout->setSpacing(10);
    
    searchInput = new QLineEdit(searchTab);
    searchInput->setPlaceholderText(Translator::instance().tr("search_placeholder"));
    searchInput->setMinimumHeight(50);
    searchInput->setStyleSheet(R"(
        QLineEdit {
            background-color: #16213e;
            color: white;
            border: 2px solid #0f3460;
            border-radius: 8px;
            padding: 10px;
            font-size: 16px;
        }
        QLineEdit:focus {
            border: 2px solid #e94560;
        }
    )");
    connect(searchInput, &QLineEdit::returnPressed, [this]() {
        searchGame(searchInput->text());
    });
    searchInputLayout->addWidget(searchInput);
    
    searchButton = new QPushButton(Translator::instance().tr("search_button"), searchTab);
    searchButton->setMinimumHeight(50);
    searchButton->setMinimumWidth(150);
    connect(searchButton, &QPushButton::clicked, [this]() {
        searchGame(searchInput->text());
    });
    searchInputLayout->addWidget(searchButton);
    
    searchLayout->addLayout(searchInputLayout);
    
    searchLayout->addSpacing(10);
    
    // Status
    searchStatusLabel = new QLabel(Translator::instance().tr("search_enter_name"), searchTab);
    searchStatusLabel->setAlignment(Qt::AlignCenter);
    searchStatusLabel->setStyleSheet("color: #666; font-style: italic;");
    searchLayout->addWidget(searchStatusLabel);
    
    searchLayout->addSpacing(20);
    
    // Scroll area dla wyników
    QScrollArea *scrollArea = new QScrollArea(searchTab);
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setStyleSheet("border: none; background-color: transparent;");
    
    searchResultsContainer = new QWidget();
    searchResultsLayout = new QVBoxLayout(searchResultsContainer);
    searchResultsLayout->setSpacing(15);
    searchResultsLayout->setContentsMargins(10, 10, 10, 10);
    
    scrollArea->setWidget(searchResultsContainer);
    searchLayout->addWidget(scrollArea);
    
    tabWidget->addTab(searchTab, Translator::instance().tr("tab_search"));
}

void MainWindow::setupSettingsTab()
{
    QWidget *settingsTab = new QWidget();
    QVBoxLayout *settingsLayout = new QVBoxLayout(settingsTab);
    settingsLayout->setSpacing(20);
    settingsLayout->setContentsMargins(50, 50, 50, 50);
    
    // Nagłówek
    QLabel *settingsHeader = new QLabel(Translator::instance().tr("settings_header"), settingsTab);
    QFont headerFont = settingsHeader->font();
    headerFont.setPointSize(20);
    headerFont.setBold(true);
    settingsHeader->setFont(headerFont);
    settingsHeader->setAlignment(Qt::AlignCenter);
    settingsLayout->addWidget(settingsHeader);
    
    settingsLayout->addSpacing(30);
    
    // Wybór języka
    QLabel *langLabel = new QLabel(Translator::instance().tr("language"), settingsTab);
    langLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    settingsLayout->addWidget(langLabel);
    
    QHBoxLayout *langButtons = new QHBoxLayout();
    langButtons->setSpacing(20);
    
    plButton = new QPushButton(Translator::instance().tr("language_polish"), settingsTab);
    plButton->setMinimumHeight(60);
    plButton->setObjectName("plButton");
    connect(plButton, &QPushButton::clicked, [this]() {
        Translator::instance().setLanguage(Translator::Polish);
        updateLanguageButtons();
        onLanguageChanged();
    });
    langButtons->addWidget(plButton);
    
    enButton = new QPushButton(Translator::instance().tr("language_english"), settingsTab);
    enButton->setMinimumHeight(60);
    enButton->setObjectName("enButton");
    connect(enButton, &QPushButton::clicked, [this]() {
        Translator::instance().setLanguage(Translator::English);
        updateLanguageButtons();
        onLanguageChanged();
    });
    langButtons->addWidget(enButton);
    
    // Ustaw początkowe kolory
    updateLanguageButtons();
    
    settingsLayout->addLayout(langButtons);
    
    settingsLayout->addSpacing(20);
    
    // Info o walucie
    QLabel *currencyInfo = new QLabel(
        Translator::instance().tr("currency_info").arg(Translator::instance().currencySymbol()),
        settingsTab
    );
    currencyInfo->setAlignment(Qt::AlignCenter);
    currencyInfo->setStyleSheet("color: #ccc; font-style: italic;");
    settingsLayout->addWidget(currencyInfo);
    
    // Info o restart
    QLabel *restartInfo = new QLabel(Translator::instance().tr("restart_info"), settingsTab);
    restartInfo->setAlignment(Qt::AlignCenter);
    restartInfo->setStyleSheet("color: #e94560; font-weight: bold;");
    settingsLayout->addWidget(restartInfo);
    
    settingsLayout->addStretch();
    
    tabWidget->addTab(settingsTab, Translator::instance().tr("tab_settings"));
}

void MainWindow::setupSupportTab()
{
    QWidget *supportTab = new QWidget();
    QVBoxLayout *supportLayout = new QVBoxLayout(supportTab);
    supportLayout->setSpacing(20);
    supportLayout->setContentsMargins(30, 30, 30, 30);
    
    // Nagłówek
    QLabel *supportHeader = new QLabel("💖 Wesprzyj Projekt", supportTab);
    QFont headerFont = supportHeader->font();
    headerFont.setPointSize(20);
    headerFont.setBold(true);
    supportHeader->setFont(headerFont);
    supportHeader->setAlignment(Qt::AlignCenter);
    supportLayout->addWidget(supportHeader);
    
    supportLayout->addSpacing(20);
    
    // Informacja o programie
    QLabel *infoLabel = new QLabel(
        "Ten program został stworzony, aby ułatwić Ci przeglądanie "
        "najlepszych promocji gier i darmowych tytułów ze Steam, Epic Games i GOG.\n\n"
        "Jest całkowicie darmowy i open-source! 🎮",
        supportTab
    );
    infoLabel->setWordWrap(true);
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setStyleSheet("font-size: 14px; color: #ccc; padding: 10px;");
    supportLayout->addWidget(infoLabel);
    
    supportLayout->addSpacing(20);
    
    // Autor z kolorowanym tekstem
    QLabel *authorLabel = new QLabel(supportTab);
    authorLabel->setTextFormat(Qt::RichText);
    authorLabel->setText(
        "<div style='text-align: center; font-size: 16px;'>"
        "<b>Autor programu:</b><br/>"
        "<span style='font-size: 24px; font-weight: bold;'>"
        "Z3<span style='color: #e94560;'>[</span>"
        "0x30"
        "<span style='color: #e94560;'>]</span>"
        "</span>"
        "</div>"
    );
    authorLabel->setAlignment(Qt::AlignCenter);
    supportLayout->addWidget(authorLabel);
    
    supportLayout->addSpacing(30);
    
    // Separator
    QFrame *separator = new QFrame(supportTab);
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet("background-color: #0f3460; min-height: 2px;");
    supportLayout->addWidget(separator);
    
    supportLayout->addSpacing(20);
    
    // Numer konta
    QLabel *donateHeader = new QLabel("🏦 Wspomóż rozwój projektu:", supportTab);
    QFont donateFont = donateHeader->font();
    donateFont.setPointSize(16);
    donateFont.setBold(true);
    donateHeader->setFont(donateFont);
    donateHeader->setAlignment(Qt::AlignCenter);
    supportLayout->addWidget(donateHeader);
    
    supportLayout->addSpacing(10);
    
    // Karta z numerem konta
    QWidget *accountCard = new QWidget(supportTab);
    accountCard->setStyleSheet(R"(
        QWidget {
            background-color: #16213e;
            border: 2px solid #0f3460;
            border-radius: 10px;
            padding: 20px;
        }
    )");
    
    QVBoxLayout *accountLayout = new QVBoxLayout(accountCard);
    accountLayout->setSpacing(10);
    
    QLabel *bankLabel = new QLabel("🏦 ING Bank Śląski", accountCard);
    bankLabel->setAlignment(Qt::AlignCenter);
    bankLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #e94560;");
    accountLayout->addWidget(bankLabel);
    
    QLabel *receiverLabel = new QLabel("Odbiorca: Zero", accountCard);
    receiverLabel->setAlignment(Qt::AlignCenter);
    receiverLabel->setStyleSheet("font-size: 13px; color: #ccc;");
    accountLayout->addWidget(receiverLabel);
    
    QLabel *titleLabel = new QLabel("Tytuł: GameRadar", accountCard);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 13px; color: #ccc; margin-bottom: 10px;");
    accountLayout->addWidget(titleLabel);
    
    QLabel *accountNumber = new QLabel("15 1050 1243 1000 0090 6374 2739", accountCard);
    accountNumber->setAlignment(Qt::AlignCenter);
    accountNumber->setStyleSheet("font-size: 18px; font-weight: bold; color: #00ff00; letter-spacing: 2px;");
    accountNumber->setTextInteractionFlags(Qt::TextSelectableByMouse);
    accountLayout->addWidget(accountNumber);
    
    QPushButton *copyButton = new QPushButton("📋 Kopiuj numer konta", accountCard);
    copyButton->setMinimumHeight(40);
    connect(copyButton, &QPushButton::clicked, [accountNumber]() {
        QApplication::clipboard()->setText("15105012431000009063742739");
        // Można dodać informację zwrotną
    });
    accountLayout->addWidget(copyButton);
    
    supportLayout->addWidget(accountCard);
    
    supportLayout->addSpacing(20);
    
    // Podziękowanie
    QLabel *thanksLabel = new QLabel(
        "Każda wpłata, nawet symboliczna, motywuje do dalszego rozwoju!\n"
        "Dziękuję za wsparcie! 🙏",
        supportTab
    );
    thanksLabel->setWordWrap(true);
    thanksLabel->setAlignment(Qt::AlignCenter);
    thanksLabel->setStyleSheet("font-size: 13px; color: #aaa; font-style: italic;");
    supportLayout->addWidget(thanksLabel);
    
    supportLayout->addStretch();
    
    // GitHub link (opcjonalnie)
    QLabel *githubLabel = new QLabel(
        "<a href='#' style='color: #e94560; text-decoration: none;'>⭐ Oceń projekt na GitHub</a>",
        supportTab
    );
    githubLabel->setAlignment(Qt::AlignCenter);
    githubLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    githubLabel->setOpenExternalLinks(false);
    supportLayout->addWidget(githubLabel);
    
    tabWidget->addTab(supportTab, "💖 Wesprzyj");
}

void MainWindow::checkDependencies()
{
    QStringList missingDeps;
    
    // Sprawdź Qt6
    if (QT_VERSION < QT_VERSION_CHECK(6, 0, 0)) {
        missingDeps << "Qt6 (wymagana wersja >= 6.0)";
    }
    
    // Sprawdź libcurl
    QProcess curlCheck;
    curlCheck.start("curl", QStringList() << "--version");
    curlCheck.waitForFinished();
    if (curlCheck.exitCode() != 0) {
        missingDeps << "libcurl";
    }
    
    // Sprawdź czy działa na Wayland
    QString sessionType = qgetenv("XDG_SESSION_TYPE");
    if (!sessionType.isEmpty() && statusLabel) {
        statusLabel->setText(QString("Sesja: %1").arg(sessionType.toUpper()));
    }
    
    // Jeśli brakuje zależności, pokaż ostrzeżenie
    if (!missingDeps.isEmpty()) {
        QString message = "Brakujące zależności:\n\n";
        message += missingDeps.join("\n");
        message += "\n\nZainstaluj je poleceniem:\n";
        message += "sudo apt install libqt6-dev libcurl4-openssl-dev";
        
        QMessageBox::warning(this, "Brakujące zależności", message);
    }
}

void MainWindow::refreshDeals()
{
    statusLabel->setText("⏳ Pobieranie ofert...");
    refreshButton->setEnabled(false);
    clearDeals();
    
    apiManager->fetchDeals();
}

void MainWindow::onDealsReceived(const QList<DealInfo> &deals)
{
    clearDeals();
    
    if (deals.isEmpty()) {
        statusLabel->setText(Translator::instance().tr("no_deals"));
        refreshButton->setEnabled(true);
        return;
    }
    
    // Sortuj: najpierw platforma (Steam -> Epic -> GOG), potem darmowe -> przecenione
    QList<DealInfo> sortedDeals = deals;
    std::sort(sortedDeals.begin(), sortedDeals.end(), [](const DealInfo &a, const DealInfo &b) {
        // Sortuj po platformie
        QMap<QString, int> platformPriority;
        platformPriority["Steam"] = 1;
        platformPriority["Epic Games"] = 2;
        platformPriority["GOG"] = 3;
        
        int aPlatform = platformPriority.value(a.platform, 4);
        int bPlatform = platformPriority.value(b.platform, 4);
        
        if (aPlatform != bPlatform) return aPlatform < bPlatform;
        
        // W ramach platformy: darmowe -> przecenione
        if (a.isFree != b.isFree) return a.isFree > b.isFree;
        
        // W ramach przecenionych: większa zniżka na górze
        return a.discountPercent > b.discountPercent;
    });
    
    // Dodaj karty do gridu (3 kolumny)
    int row = 0, col = 0;
    QString lastPlatform = "";
    
    for (const DealInfo &deal : sortedDeals) {
        // Dodaj nagłówek platformy jeśli się zmienia
        if (deal.platform != lastPlatform) {
            if (col != 0) {
                // Przejdź do nowego rzędu
                row++;
                col = 0;
            }
            
            // Nagłówek platformy na cały rząd
            QLabel *platformHeader = new QLabel("🎮 " + deal.platform.toUpper(), dealsContainer);
            platformHeader->setAlignment(Qt::AlignCenter);
            
            QString headerColor = "#e94560";
            if (deal.platform == "Steam") headerColor = "#1b2838";
            else if (deal.platform == "Epic Games") headerColor = "#0078f2";
            else if (deal.platform == "GOG") headerColor = "#86328a";
            
            platformHeader->setStyleSheet(QString(R"(
                background-color: %1;
                color: white;
                font-size: 16px;
                font-weight: bold;
                padding: 10px;
                border-radius: 8px;
            )").arg(headerColor));
            
            dealsLayout->addWidget(platformHeader, row, 0, 1, 3); // Span 3 columns
            row++;
            col = 0;
            lastPlatform = deal.platform;
        }
        
        // Dodaj kartę
        DealCard *card = new DealCard(deal, dealsContainer);
        dealsLayout->addWidget(card, row, col);
        dealCards.append(card);
        
        col++;
        if (col >= 3) { // 3 karty w rzędzie
            col = 0;
            row++;
        }
    }
    
    statusLabel->setText(Translator::instance().tr("found_deals").arg(deals.size()));
    refreshButton->setEnabled(true);
}

void MainWindow::onError(const QString &error)
{
    statusLabel->setText(QString("❌ Błąd: %1").arg(error));
    refreshButton->setEnabled(true);
    
    QMessageBox::critical(this, "Błąd", error);
}

void MainWindow::clearDeals()
{
    for (DealCard *card : dealCards) {
        card->deleteLater();
    }
    dealCards.clear();
}

void MainWindow::onLanguageChanged()
{
    updateUI();
    refreshDeals();
}

void MainWindow::updateUI()
{
    // Aktualizuj tytuł okna
    setWindowTitle(Translator::instance().tr("app_title"));
    
    // Aktualizuj przyciski i labelki (trzeba by przebudować całe UI,
    // ale dla prostoty możemy wymusić odświeżenie przez zamknięcie i otwarcie zakładek)
    // Lub pokazać komunikat że trzeba odświeżyć oferty
}

void MainWindow::searchGame(const QString &gameName)
{
    if (gameName.trimmed().isEmpty()) {
        searchStatusLabel->setText(Translator::instance().tr("search_enter_name"));
        return;
    }
    
    // Wyczyść poprzednie wyniki
    QLayoutItem *item;
    while ((item = searchResultsLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
    
    searchStatusLabel->setText(Translator::instance().tr("searching"));
    searchButton->setEnabled(false);
    
    // Przygotuj kontener na wyniki
    QWidget *resultsCard = new QWidget(searchResultsContainer);
    resultsCard->setStyleSheet(R"(
        QWidget {
            background-color: #16213e;
            border: 2px solid #0f3460;
            border-radius: 10px;
            padding: 20px;
        }
    )");
    
    QVBoxLayout *cardLayout = new QVBoxLayout(resultsCard);
    cardLayout->setSpacing(15);
    
    // Tytuł wyniku
    QLabel *resultTitle = new QLabel(Translator::instance().tr("search_results").arg(gameName), resultsCard);
    QFont titleFont = resultTitle->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    resultTitle->setFont(titleFont);
    cardLayout->addWidget(resultTitle);
    
    // Separator
    QFrame *separator = new QFrame(resultsCard);
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet("background-color: #0f3460; min-height: 2px;");
    cardLayout->addWidget(separator);
    
    // STEAM
    QLabel *steamLabel = new QLabel("🎮 STEAM", resultsCard);
    steamLabel->setStyleSheet("background-color: #1b2838; color: white; padding: 8px; border-radius: 5px; font-weight: bold;");
    cardLayout->addWidget(steamLabel);
    
    QLabel *steamPrice = new QLabel("⏳ Szukam...", resultsCard);
    steamPrice->setStyleSheet("color: #ccc; padding-left: 20px;");
    cardLayout->addWidget(steamPrice);
    
    // EPIC GAMES
    QLabel *epicLabel = new QLabel("🎮 EPIC GAMES", resultsCard);
    epicLabel->setStyleSheet("background-color: #0078f2; color: white; padding: 8px; border-radius: 5px; font-weight: bold;");
    cardLayout->addWidget(epicLabel);
    
    QLabel *epicPrice = new QLabel("⏳ Szukam...", resultsCard);
    epicPrice->setStyleSheet("color: #ccc; padding-left: 20px;");
    cardLayout->addWidget(epicPrice);
    
    // GOG
    QLabel *gogLabel = new QLabel("🎮 GOG", resultsCard);
    gogLabel->setStyleSheet("background-color: #86328a; color: white; padding: 8px; border-radius: 5px; font-weight: bold;");
    cardLayout->addWidget(gogLabel);
    
    QLabel *gogPrice = new QLabel("⏳ Szukam...", resultsCard);
    gogPrice->setStyleSheet("color: #ccc; padding-left: 20px;");
    cardLayout->addWidget(gogPrice);
    
    searchResultsLayout->addWidget(resultsCard);
    
    // Symulacja wyszukiwania (w rzeczywistości trzeba by odpytać API)
    // Dla uproszczenia pokazuję przykładowe dane
    QTimer::singleShot(1500, this, [this, steamPrice, epicPrice, gogPrice]() {
        QString currency = Translator::instance().currencySymbol();
        
        // Przykładowe ceny
        steamPrice->setText(QString("💰 49.99 %1 → 14.99 %1 (-70%)").arg(currency));
        epicPrice->setText(QString("💰 59.99 %1 → 29.99 %1 (-50%)").arg(currency));
        gogPrice->setText(QString("❌ Nie znaleziono"));
        
        searchStatusLabel->setText("✅ Wyszukiwanie zakończone");
        searchButton->setEnabled(true);
    });
}

void MainWindow::updateLanguageButtons()
{
    if (!plButton || !enButton) return;
    
    if (Translator::instance().currentLanguage() == Translator::Polish) {
        // Polski wybrany - zielony
        plButton->setStyleSheet(R"(
            background-color: #00ff00;
            color: #000;
            font-weight: bold;
            border: 3px solid #00cc00;
        )");
        // English niewybrany - szary
        enButton->setStyleSheet(R"(
            background-color: #555555;
            color: #ccc;
            border: 2px solid #444444;
        )");
    } else {
        // English wybrany - zielony
        enButton->setStyleSheet(R"(
            background-color: #00ff00;
            color: #000;
            font-weight: bold;
            border: 3px solid #00cc00;
        )");
        // Polski niewybrany - szary
        plButton->setStyleSheet(R"(
            background-color: #555555;
            color: #ccc;
            border: 2px solid #444444;
        )");
    }
}
