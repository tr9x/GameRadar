#ifndef APIMANAGER_H
#define APIMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

struct DealInfo {
    QString title;
    QString description;
    QString originalPrice;
    QString discountPrice;
    int discountPercent;
    QString platform; // "Steam", "Epic Games" lub "GOG"
    QString url;
    QString imageUrl;
    bool isFree;
    QString endDate;
    QString steamAppId; // Steam App ID do pobierania cen
};

class APIManager : public QObject {
    Q_OBJECT

public:
    explicit APIManager(QObject *parent = nullptr);
    void fetchDeals();

signals:
    void dealsReceived(const QList<DealInfo> &deals);
    void error(const QString &errorMessage);

private slots:
    void onSteamDealsReceived();
    void onEpicDealsReceived();
    void onEpicSalesReceived();
    void onGOGDealsReceived();
    void onNetworkError(QNetworkReply::NetworkError error);

private:
    void fetchSteamDeals();
    void fetchSteamDealsByDiscount(int minDiscount, int maxDiscount, int limit);
    void fetchEpicDeals();
    void fetchEpicSales();
    void fetchGOGDeals();
    QList<DealInfo> parseSteamResponse(const QByteArray &data);
    QList<DealInfo> parseEpicResponse(const QByteArray &data);
    QList<DealInfo> parseEpicSalesResponse(const QByteArray &data);
    QList<DealInfo> parseGOGResponse(const QByteArray &data);
    
    QNetworkAccessManager *networkManager;
    QList<DealInfo> collectedDeals;
    int pendingRequests;
};

#endif // APIMANAGER_H
