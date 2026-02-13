#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QTabWidget>
#include <QLineEdit>
#include "apimanager.h"
#include "dealcard.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void refreshDeals();
    void onDealsReceived(const QList<DealInfo> &deals);
    void onError(const QString &error);
    void onLanguageChanged();

private:
    void setupUI();
    void checkDependencies();
    void clearDeals();
    void setupSupportTab();
    void setupSettingsTab();
    void setupSearchTab();
    void updateUI();
    void updateLanguageButtons();
    void searchGame(const QString &gameName);
    
    QWidget *centralWidget;
    QTabWidget *tabWidget;
    QVBoxLayout *mainLayout;
    QScrollArea *scrollArea;
    QWidget *dealsContainer;
    QGridLayout *dealsLayout; // Grid dla kafelków 3x?
    
    QPushButton *refreshButton;
    QLabel *statusLabel;
    QTimer *autoRefreshTimer;
    
    // Przyciski języka
    QPushButton *plButton;
    QPushButton *enButton;
    
    // Zakładka Szukaj
    QLineEdit *searchInput;
    QPushButton *searchButton;
    QLabel *searchStatusLabel;
    QWidget *searchResultsContainer;
    QVBoxLayout *searchResultsLayout;
    
    APIManager *apiManager;
    QList<DealCard*> dealCards;
};

#endif // MAINWINDOW_H
