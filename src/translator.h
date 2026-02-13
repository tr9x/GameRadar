#ifndef TRANSLATOR_H
#define TRANSLATOR_H

#include <QString>
#include <QMap>

class Translator {
public:
    enum Language {
        Polish,
        English
    };
    
    static Translator& instance();
    
    void setLanguage(Language lang);
    Language currentLanguage() const { return m_currentLanguage; }
    
    QString tr(const QString &key) const;
    QString currencySymbol() const;
    double convertPrice(double priceUSD) const;
    
private:
    Translator();
    Language m_currentLanguage;
    QMap<QString, QString> m_translations;
    
    void loadTranslations();
};

#endif // TRANSLATOR_H
