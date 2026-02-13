#ifndef DEALCARD_H
#define DEALCARD_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "apimanager.h"

class DealCard : public QWidget {
    Q_OBJECT

public:
    explicit DealCard(const DealInfo &deal, QWidget *parent = nullptr);

private slots:
    void onImageDownloaded();
    void openDealUrl();
    void onSteamPriceReceived();

private:
    void setupUI();
    void downloadImage(const QString &url);
    void fetchSteamPrice();
    void updatePriceDisplay();
    
    DealInfo dealInfo;
    
    QLabel *imageLabel;
    QLabel *titleLabel;
    QLabel *descriptionLabel;
    QLabel *priceLabel;
    QLabel *platformLabel;
    QPushButton *openButton;
    
    QNetworkAccessManager *imageDownloader;
    
    // Rzeczywiste ceny Steam (jeśli pobrane)
    bool hasSteamPrice;
    double steamOriginalPrice;
    double steamFinalPrice;
};

#endif // DEALCARD_H
