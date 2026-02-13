#include "dealcard.h"
#include "translator.h"
#include <QDesktopServices>
#include <QUrl>
#include <QNetworkRequest>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

DealCard::DealCard(const DealInfo &deal, QWidget *parent)
    : QWidget(parent)
    , dealInfo(deal)
    , hasSteamPrice(false)
    , steamOriginalPrice(0.0)
    , steamFinalPrice(0.0)
{
    imageDownloader = new QNetworkAccessManager(this);
    setupUI();
    
    if (!dealInfo.imageUrl.isEmpty()) {
        downloadImage(dealInfo.imageUrl);
    }
    
    // Jeśli to Steam i mamy AppID i język polski - pobierz prawdziwe ceny
    if (dealInfo.platform == "Steam" && 
        !dealInfo.steamAppId.isEmpty() && 
        Translator::instance().currentLanguage() == Translator::Polish) {
        fetchSteamPrice();
    }
}

void DealCard::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this); // Zmienione na vertical
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    // Obrazek gry
    imageLabel = new QLabel(this);
    imageLabel->setFixedSize(150, 84); // Mniejszy dla 3 kolumn
    imageLabel->setScaledContents(true);
    imageLabel->setStyleSheet("border-radius: 8px; background-color: #0f3460;");
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setText("🎮");
    mainLayout->addWidget(imageLabel);
    
    // Tytuł
    titleLabel = new QLabel(dealInfo.title, this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(12); // Mniejszy
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setWordWrap(true);
    titleLabel->setMaximumHeight(50);
    mainLayout->addWidget(titleLabel);
    
    // Platforma
    platformLabel = new QLabel(dealInfo.platform, this);
    
    // Kolor badge w zależności od platformy
    QString badgeColor = "#e94560"; // domyślny (czerwony)
    if (dealInfo.platform == "Steam") {
        badgeColor = "#1b2838"; // Steam blue-dark
    } else if (dealInfo.platform == "Epic Games") {
        badgeColor = "#0078f2"; // Epic blue
    } else if (dealInfo.platform == "GOG") {
        badgeColor = "#86328a"; // GOG purple
    }
    
    platformLabel->setStyleSheet(QString(R"(
        background-color: %1;
        color: white;
        padding: 5px 10px;
        border-radius: 5px;
        font-weight: bold;
    )").arg(badgeColor));
    platformLabel->setMaximumWidth(150);
    mainLayout->addWidget(platformLabel);
    
    // Opis (skrócony)
    if (!dealInfo.description.isEmpty()) {
        descriptionLabel = new QLabel(dealInfo.description, this);
        descriptionLabel->setWordWrap(true);
        descriptionLabel->setMaximumHeight(40);
        descriptionLabel->setStyleSheet("color: #aaa; font-size: 10px;");
        mainLayout->addWidget(descriptionLabel);
    }
    
    // Cena - utworz label, ale wypełnij przez updatePriceDisplay()
    priceLabel = new QLabel(this);
    priceLabel->setTextFormat(Qt::RichText);
    mainLayout->addWidget(priceLabel);
    
    // Ustaw początkową cenę (może być zaktualizowana po pobraniu z Steam)
    updatePriceDisplay();
    
    mainLayout->addStretch();
    
    // Przycisk otwórz
    openButton = new QPushButton(Translator::instance().tr("open_browser"), this);
    openButton->setMinimumHeight(30);
    openButton->setCursor(Qt::PointingHandCursor);
    connect(openButton, &QPushButton::clicked, this, &DealCard::openDealUrl);
    mainLayout->addWidget(openButton);
    
    // Stylizacja karty
    setStyleSheet(R"(
        DealCard {
            background-color: #16213e;
            border-radius: 10px;
            border: 2px solid #0f3460;
        }
        DealCard:hover {
            border-color: #e94560;
        }
    )");
    
    setMinimumHeight(320); // Dopasowane do pionowego layoutu
    setMaximumWidth(400);
}

void DealCard::downloadImage(const QString &url)
{
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "GameDealsViewer/1.0");
    
    QNetworkReply *reply = imageDownloader->get(request);
    connect(reply, &QNetworkReply::finished, this, &DealCard::onImageDownloaded);
}

void DealCard::onImageDownloaded()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray imageData = reply->readAll();
        QPixmap pixmap;
        pixmap.loadFromData(imageData);
        
        if (!pixmap.isNull()) {
            imageLabel->setPixmap(pixmap);
        }
    }
    
    reply->deleteLater();
}

void DealCard::openDealUrl()
{
    if (!dealInfo.url.isEmpty()) {
        qDebug() << "Otwieranie URL:" << dealInfo.url;
        bool opened = QDesktopServices::openUrl(QUrl(dealInfo.url));
        if (!opened) {
            qDebug() << "Nie udało się otworzyć URL!";
        }
    } else {
        qDebug() << "URL jest pusty!";
    }
}

void DealCard::fetchSteamPrice()
{
    // Steam Store API - pobierz ceny dla Polski (cc=pl)
    QString url = QString("https://store.steampowered.com/api/appdetails?appids=%1&cc=pl&filters=price_overview")
                  .arg(dealInfo.steamAppId);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "GameRadar/2.5");
    
    QNetworkReply *reply = imageDownloader->get(request);
    connect(reply, &QNetworkReply::finished, this, &DealCard::onSteamPriceReceived);
}

void DealCard::onSteamPriceReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        
        if (doc.isObject()) {
            QJsonObject root = doc.object();
            QJsonObject appData = root[dealInfo.steamAppId].toObject();
            
            if (appData["success"].toBool()) {
                QJsonObject priceData = appData["data"].toObject()["price_overview"].toObject();
                
                // Ceny w groszach (centach)
                int finalPriceCents = priceData["final"].toInt();
                int initialPriceCents = priceData["initial"].toInt();
                
                // Konwertuj na złotówki
                steamFinalPrice = finalPriceCents / 100.0;
                steamOriginalPrice = (initialPriceCents > 0) ? initialPriceCents / 100.0 : steamFinalPrice;
                
                hasSteamPrice = true;
                
                // Zaktualizuj wyświetlanie ceny
                updatePriceDisplay();
                
                qDebug() << "Pobrano ceny Steam PL dla" << dealInfo.title 
                         << "- przed:" << steamOriginalPrice << "zł, po:" << steamFinalPrice << "zł";
            }
        }
    } else {
        qDebug() << "Błąd pobierania cen Steam:" << reply->errorString();
    }
    
    reply->deleteLater();
}

void DealCard::updatePriceDisplay()
{
    QString priceText;
    QString freeText = Translator::instance().tr("free");
    QString paidText = Translator::instance().tr("paid");
    QString currency = Translator::instance().currencySymbol();
    
    if (dealInfo.isFree) {
        priceText = QString("<span style='text-decoration: line-through; color: #888;'>%1</span><br>"
                           "<span style='color: #00ff00; font-size: 16px; font-weight: bold;'>%2!</span>")
                    .arg(paidText)
                    .arg(freeText);
    } else {
        // Jeśli mamy prawdziwe ceny Steam i język polski - użyj ich
        if (hasSteamPrice && Translator::instance().currentLanguage() == Translator::Polish) {
            priceText = QString("<span style='text-decoration: line-through; color: #888;'>%1 zł</span><br>"
                               "<span style='color: #e94560; font-size: 14px; font-weight: bold;'>%2 zł</span> "
                               "<span style='color: #00ff00;'>-%3%</span>")
                        .arg(QString::number(steamOriginalPrice, 'f', 2))
                        .arg(QString::number(steamFinalPrice, 'f', 2))
                        .arg(dealInfo.discountPercent);
        } else {
            // Parsuj ceny (zakładając format "$XX.XX")
            QString origPrice = dealInfo.originalPrice;
            QString salePrice = dealInfo.discountPrice;
            
            // Usuń symbol $ i parsuj
            origPrice.remove('$');
            salePrice.remove('$');
            
            double origValue = origPrice.toDouble();
            double saleValue = salePrice.toDouble();
            
            // Przelicz jeśli polski
            origValue = Translator::instance().convertPrice(origValue);
            saleValue = Translator::instance().convertPrice(saleValue);
            
            priceText = QString("<span style='text-decoration: line-through; color: #888;'>%1%2</span><br>"
                               "<span style='color: #e94560; font-size: 14px; font-weight: bold;'>%3%4</span> "
                               "<span style='color: #00ff00;'>-%5%</span>")
                        .arg(QString::number(origValue, 'f', 2))
                        .arg(currency)
                        .arg(QString::number(saleValue, 'f', 2))
                        .arg(currency)
                        .arg(dealInfo.discountPercent);
        }
    }
    
    priceLabel->setText(priceText);
}
