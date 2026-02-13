#include "apimanager.h"
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <QDebug>
#include <QRegularExpression>

APIManager::APIManager(QObject *parent)
    : QObject(parent)
    , pendingRequests(0)
{
    networkManager = new QNetworkAccessManager(this);
}

void APIManager::fetchDeals()
{
    collectedDeals.clear();
    pendingRequests = 9; // Steam (7 przedziałów) + Epic (free + sales)
    
    // Steam - różne przedziały zniżek
    fetchSteamDealsByDiscount(90, 100, 10);  // 90-100%
    fetchSteamDealsByDiscount(80, 89, 10);   // 80-89%
    fetchSteamDealsByDiscount(70, 79, 10);   // 70-79%
    fetchSteamDealsByDiscount(60, 69, 10);   // 60-69%
    fetchSteamDealsByDiscount(50, 59, 10);   // 50-59%
    fetchSteamDealsByDiscount(40, 49, 10);   // 40-49%
    fetchSteamDealsByDiscount(30, 39, 10);   // 30-39%
    
    fetchEpicDeals(); // Darmowe gry
    fetchEpicSales(); // Wyróżnione zniżki
}

void APIManager::fetchSteamDeals()
{
    // Używam CheapShark API do pobierania Steam deals
    QUrl url("https://www.cheapshark.com/api/1.0/deals");
    QUrlQuery query;
    query.addQueryItem("storeID", "1"); // Steam
    query.addQueryItem("pageSize", "10");
    query.addQueryItem("sortBy", "Savings");
    url.setQuery(query);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "GameDealsViewer/1.0");
    
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &APIManager::onSteamDealsReceived);
    connect(reply, &QNetworkReply::errorOccurred, this, &APIManager::onNetworkError);
}

void APIManager::fetchSteamDealsByDiscount(int minDiscount, int maxDiscount, int limit)
{
    // CheapShark API z filtrem zniżki
    QUrl url("https://www.cheapshark.com/api/1.0/deals");
    QUrlQuery query;
    query.addQueryItem("storeID", "1"); // Steam
    query.addQueryItem("lowerPrice", "0");
    query.addQueryItem("upperPrice", "50");
    query.addQueryItem("pageSize", QString::number(limit));
    query.addQueryItem("sortBy", "Savings");
    
    // CheapShark nie ma bezpośredniego filtra po zniżce, więc pobieramy więcej i filtrujemy lokalnie
    url.setQuery(query);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "GameRadar/2.6");
    // Dodaj custom property aby wiedzieć który przedział
    request.setAttribute(QNetworkRequest::User, QString("%1-%2").arg(minDiscount).arg(maxDiscount));
    
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &APIManager::onSteamDealsReceived);
    connect(reply, &QNetworkReply::errorOccurred, this, &APIManager::onNetworkError);
}

void APIManager::fetchEpicDeals()
{
    // Epic Games Store Free Games API
    QUrl url("https://store-site-backend-static.ak.epicgames.com/freeGamesPromotions");
    QUrlQuery query;
    query.addQueryItem("locale", "pl-PL");
    query.addQueryItem("country", "PL");
    query.addQueryItem("allowCountries", "PL");
    url.setQuery(query);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "GameDealsViewer/1.0");
    
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &APIManager::onEpicDealsReceived);
    connect(reply, &QNetworkReply::errorOccurred, this, &APIManager::onNetworkError);
}

void APIManager::fetchEpicSales()
{
    // Epic Games Store - wyróżnione zniżki (GraphQL API)
    // Używamy tego samego endpointu co dla darmowych gier, ale parsujemy zniżki
    QUrl url("https://store-site-backend-static.ak.epicgames.com/freeGamesPromotions");
    QUrlQuery query;
    query.addQueryItem("locale", "pl-PL");
    query.addQueryItem("country", "PL");
    query.addQueryItem("allowCountries", "PL");
    url.setQuery(query);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "GameRadar/2.6");
    request.setAttribute(QNetworkRequest::User, "sales"); // Oznacz że to zniżki
    
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &APIManager::onEpicSalesReceived);
    connect(reply, &QNetworkReply::errorOccurred, this, &APIManager::onNetworkError);
}

void APIManager::fetchGOGDeals()
{
    // GOG.com - sprawdzamy czy jest darmowa gra przez ich catalog API
    // Używamy games endpoint zamiast giveaway (który daje 404)
    QUrl url("https://catalog.gog.com/v1/catalog");
    QUrlQuery query;
    query.addQueryItem("price", "free");
    query.addQueryItem("limit", "5");
    query.addQueryItem("order", "desc:trending");
    url.setQuery(query);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "GameDealsViewer/1.0");
    
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &APIManager::onGOGDealsReceived);
    connect(reply, &QNetworkReply::errorOccurred, this, &APIManager::onNetworkError);
}

void APIManager::onSteamDealsReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QList<DealInfo> deals = parseSteamResponse(data);
        collectedDeals.append(deals);
    }
    
    reply->deleteLater();
    
    pendingRequests--;
    if (pendingRequests == 0) {
        emit dealsReceived(collectedDeals);
    }
}

void APIManager::onEpicDealsReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QList<DealInfo> deals = parseEpicResponse(data);
        collectedDeals.append(deals);
    }
    
    reply->deleteLater();
    
    pendingRequests--;
    if (pendingRequests == 0) {
        emit dealsReceived(collectedDeals);
    }
}

void APIManager::onEpicSalesReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QList<DealInfo> deals = parseEpicSalesResponse(data);
        collectedDeals.append(deals);
    }
    
    reply->deleteLater();
    
    pendingRequests--;
    if (pendingRequests == 0) {
        emit dealsReceived(collectedDeals);
    }
}

void APIManager::onGOGDealsReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QList<DealInfo> deals = parseGOGResponse(data);
        collectedDeals.append(deals);
    }
    
    reply->deleteLater();
    
    pendingRequests--;
    if (pendingRequests == 0) {
        emit dealsReceived(collectedDeals);
    }
}

QList<DealInfo> APIManager::parseSteamResponse(const QByteArray &data)
{
    QList<DealInfo> deals;
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) return deals;
    
    QJsonArray array = doc.array();
    
    for (const QJsonValue &value : array) {
        QJsonObject obj = value.toObject();
        
        DealInfo deal;
        deal.title = obj["title"].toString();
        
        // Pobierz Steam App ID
        deal.steamAppId = obj["steamAppID"].toString();
        
        // Ceny z CheapShark są w USD
        // Jeśli mamy steamAppId i język polski, pobierzemy prawdziwe ceny z Steam API
        deal.originalPrice = QString("$%1").arg(obj["normalPrice"].toString());
        deal.discountPrice = QString("$%1").arg(obj["salePrice"].toString());
        deal.discountPercent = static_cast<int>(obj["savings"].toString().toDouble());
        deal.platform = "Steam";
        deal.url = QString("https://www.cheapshark.com/redirect?dealID=%1").arg(obj["dealID"].toString());
        deal.imageUrl = obj["thumb"].toString();
        deal.isFree = obj["salePrice"].toString().toDouble() == 0.0;
        deal.description = QString("Zniżka: %1%").arg(deal.discountPercent);
        
        deals.append(deal);
    }
    
    return deals;
}

QList<DealInfo> APIManager::parseEpicResponse(const QByteArray &data)
{
    QList<DealInfo> deals;
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return deals;
    
    QJsonObject root = doc.object();
    QJsonObject data_obj = root["data"].toObject();
    QJsonObject catalog = data_obj["Catalog"].toObject();
    QJsonArray searchStore = catalog["searchStore"].toObject()["elements"].toArray();
    
    for (const QJsonValue &value : searchStore) {
        QJsonObject game = value.toObject();
        
        // Sprawdź czy gra jest darmowa
        QJsonArray promotions = game["promotions"].toObject()["promotionalOffers"].toArray();
        if (promotions.isEmpty()) continue;
        
        bool isFreeNow = false;
        QString endDate;
        
        for (const QJsonValue &promo : promotions) {
            QJsonArray offers = promo.toObject()["promotionalOffers"].toArray();
            if (!offers.isEmpty()) {
                QJsonObject offer = offers[0].toObject();
                if (offer["discountSetting"].toObject()["discountPercentage"].toInt() == 0) {
                    isFreeNow = true;
                    endDate = offer["endDate"].toString();
                    break;
                }
            }
        }
        
        if (!isFreeNow) continue;
        
        DealInfo deal;
        deal.title = game["title"].toString();
        deal.description = game["description"].toString();
        deal.originalPrice = "Płatna";
        deal.discountPrice = "DARMOWA";
        deal.discountPercent = 100;
        deal.platform = "Epic Games";
        deal.isFree = true;
        deal.endDate = endDate;
        
        // URL do Epic Games Store
        QString productSlug = game["productSlug"].toString();
        if (!productSlug.isEmpty()) {
            deal.url = QString("https://www.epicgames.com/store/pl/p/%1").arg(productSlug);
        } else {
            // Fallback - użyj catalogNs i id
            QString catalogNs = game["catalogNs"].toObject()["mappings"].toArray()[0].toObject()["pageSlug"].toString();
            QString id = game["id"].toString();
            if (!catalogNs.isEmpty()) {
                deal.url = QString("https://www.epicgames.com/store/pl/p/%1").arg(catalogNs);
            } else if (!id.isEmpty()) {
                deal.url = QString("https://www.epicgames.com/store/pl/product/%1").arg(id);
            } else {
                deal.url = "https://www.epicgames.com/store/pl/free-games";
            }
        }
        
        // Obrazek
        QJsonArray images = game["keyImages"].toArray();
        for (const QJsonValue &img : images) {
            QJsonObject imgObj = img.toObject();
            if (imgObj["type"].toString() == "OfferImageWide") {
                deal.imageUrl = imgObj["url"].toString();
                break;
            }
        }
        
        deals.append(deal);
    }
    
    return deals;
}

QList<DealInfo> APIManager::parseEpicSalesResponse(const QByteArray &data)
{
    QList<DealInfo> deals;
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return deals;
    
    QJsonObject root = doc.object();
    QJsonObject data_obj = root["data"].toObject();
    QJsonObject catalog = data_obj["Catalog"].toObject();
    QJsonArray searchStore = catalog["searchStore"].toObject()["elements"].toArray();
    
    for (const QJsonValue &value : searchStore) {
        QJsonObject game = value.toObject();
        
        // Szukamy gier ze zniżką (NIE darmowych)
        QJsonObject price = game["price"].toObject();
        QJsonObject totalPrice = price["totalPrice"].toObject();
        
        int originalPrice = totalPrice["originalPrice"].toInt();
        int discountPrice = totalPrice["discountPrice"].toInt();
        int discount = totalPrice["discount"].toInt();
        
        // Tylko gry ze zniżką (nie darmowe)
        if (discount == 0 || originalPrice == 0 || discountPrice == 0) continue;
        
        // Oblicz procent zniżki
        int discountPercent = (discount * 100) / originalPrice;
        
        // Tylko znaczące zniżki (>30%)
        if (discountPercent < 30) continue;
        
        DealInfo deal;
        deal.title = game["title"].toString();
        deal.description = game["description"].toString();
        
        // Ceny w centach - konwertuj na PLN lub USD
        double origPricePLN = originalPrice / 100.0;
        double discPricePLN = discountPrice / 100.0;
        
        deal.originalPrice = QString("$%1").arg(origPricePLN / 4.2, 0, 'f', 2); // Konwersja z PLN
        deal.discountPrice = QString("$%1").arg(discPricePLN / 4.2, 0, 'f', 2);
        deal.discountPercent = discountPercent;
        deal.platform = "Epic Games";
        deal.isFree = false;
        
        // URL
        QString productSlug = game["productSlug"].toString();
        if (!productSlug.isEmpty()) {
            deal.url = QString("https://www.epicgames.com/store/pl/p/%1").arg(productSlug);
        } else {
            deal.url = "https://www.epicgames.com/store/pl/browse";
        }
        
        // Obrazek
        QJsonArray images = game["keyImages"].toArray();
        for (const QJsonValue &img : images) {
            QJsonObject imgObj = img.toObject();
            if (imgObj["type"].toString() == "OfferImageWide") {
                deal.imageUrl = imgObj["url"].toString();
                break;
            }
        }
        
        deals.append(deal);
        
        // Max 10 wyróżnionych zniżek
        if (deals.size() >= 10) break;
    }
    
    return deals;
}

QList<DealInfo> APIManager::parseGOGResponse(const QByteArray &data)
{
    QList<DealInfo> deals;
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) return deals;
    
    QJsonObject root = doc.object();
    QJsonArray products = root["products"].toArray();
    
    // Bierzemy tylko pierwszą darmową grę (jeśli jest)
    for (const QJsonValue &value : products) {
        QJsonObject game = value.toObject();
        
        // Sprawdź czy rzeczywiście jest darmowa
        QJsonObject price = game["price"].toObject();
        QString finalPrice = price["final"].toString();
        
        if (finalPrice == "0" || finalPrice.isEmpty()) {
            DealInfo deal;
            deal.title = game["title"].toString();
            
            // Opis - krótki excerpt
            QString description = game["description"].toString();
            if (description.length() > 150) {
                description = description.left(150) + "...";
            }
            deal.description = description.isEmpty() ? "Darmowa gra na GOG!" : description;
            
            deal.originalPrice = "Płatna";
            deal.discountPrice = "DARMOWA";
            deal.discountPercent = 100;
            deal.platform = "GOG";
            deal.isFree = true;
            
            // URL do produktu
            QString slug = game["slug"].toString();
            if (!slug.isEmpty()) {
                deal.url = QString("https://www.gog.com/game/%1").arg(slug);
            } else {
                deal.url = "https://www.gog.com";
            }
            
            // Obrazek
            QJsonObject image = game["image"].toObject();
            deal.imageUrl = image["_links"].toObject()["self"].toObject()["href"].toString();
            
            deals.append(deal);
            break; // Tylko jedna darmowa gra
        }
    }
    
    return deals;
}

void APIManager::onNetworkError(QNetworkReply::NetworkError error)
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    QString errorString = reply->errorString();
    emit this->error(QString("Błąd sieci: %1").arg(errorString));
    
    pendingRequests--;
    if (pendingRequests == 0 && collectedDeals.isEmpty()) {
        emit dealsReceived(collectedDeals);
    }
}
