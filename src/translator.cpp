#include "translator.h"

Translator& Translator::instance()
{
    static Translator inst;
    return inst;
}

Translator::Translator()
    : m_currentLanguage(Polish)
{
    loadTranslations();
}

void Translator::setLanguage(Language lang)
{
    m_currentLanguage = lang;
    loadTranslations();
}

void Translator::loadTranslations()
{
    m_translations.clear();
    
    if (m_currentLanguage == Polish) {
        // Polski
        m_translations["app_title"] = "GameRadar - Steam, Epic & GOG";
        m_translations["header"] = "🎮 Promocje i Darmowe Gry";
        m_translations["refresh"] = "🔄 Odśwież";
        m_translations["loading"] = "Ładowanie...";
        m_translations["fetching"] = "⏳ Pobieranie ofert...";
        m_translations["found_deals"] = "✅ Znaleziono %1 ofert";
        m_translations["no_deals"] = "❌ Brak dostępnych ofert";
        m_translations["error"] = "❌ Błąd: %1";
        m_translations["tab_deals"] = "🎮 Oferty";
        m_translations["tab_support"] = "💖 Wesprzyj";
        m_translations["tab_search"] = "🔍 Szukaj";
        m_translations["tab_settings"] = "⚙️ Ustawienia";
        m_translations["steam"] = "STEAM";
        m_translations["epic"] = "EPIC GAMES";
        m_translations["gog"] = "GOG";
        m_translations["free_section"] = "🎁 DARMOWE";
        m_translations["sale_section"] = "💰 PRZECENIONE";
        m_translations["no_offers"] = "Brak ofert";
        m_translations["open_browser"] = "🌐 Otwórz";
        m_translations["free"] = "DARMOWA";
        m_translations["paid"] = "Płatna";
        m_translations["support_header"] = "💖 Wesprzyj Projekt";
        m_translations["support_text"] = "Ten program został stworzony, aby ułatwić Ci przeglądanie najlepszych promocji gier i darmowych tytułów ze Steam, Epic Games i GOG.\n\nJest całkowicie darmowy i open-source! 🎮";
        m_translations["author"] = "Autor programu:";
        m_translations["donate_header"] = "🏦 Wspomóż rozwój projektu:";
        m_translations["bank"] = "🏦 ING Bank Śląski";
        m_translations["receiver"] = "Odbiorca: Zero";
        m_translations["title_transfer"] = "Tytuł: GameRadar";
        m_translations["copy_account"] = "📋 Kopiuj numer konta";
        m_translations["thanks"] = "Każda wpłata, nawet symboliczna, motywuje do dalszego rozwoju!\nDziękuję za wsparcie! 🙏";
        m_translations["settings_header"] = "⚙️ Ustawienia";
        m_translations["language"] = "Język / Language:";
        m_translations["language_polish"] = "🇵🇱 Polski";
        m_translations["language_english"] = "🇬🇧 English";
        m_translations["currency_info"] = "Waluta zostanie automatycznie zmieniona na %1";
        m_translations["restart_info"] = "Zmiany zostaną zastosowane po odświeżeniu ofert.";
        m_translations["session"] = "Sesja: %1";
        m_translations["search_header"] = "🔍 Wyszukaj Grę";
        m_translations["search_placeholder"] = "Wpisz nazwę gry...";
        m_translations["search_button"] = "🔍 Szukaj";
        m_translations["search_info"] = "Wyszukaj grę i porównaj ceny na Steam, Epic Games i GOG";
        m_translations["searching"] = "⏳ Szukam...";
        m_translations["search_results"] = "Wyniki wyszukiwania dla: %1";
        m_translations["no_results"] = "Nie znaleziono gry: %1";
        m_translations["price_on"] = "Cena na %1:";
        m_translations["not_found_on"] = "Nie znaleziono na %1";
        m_translations["search_enter_name"] = "Wprowadź nazwę gry aby wyszukać";
        
    } else {
        // English
        m_translations["app_title"] = "GameRadar - Steam, Epic & GOG";
        m_translations["header"] = "🎮 Deals & Free Games";
        m_translations["refresh"] = "🔄 Refresh";
        m_translations["loading"] = "Loading...";
        m_translations["fetching"] = "⏳ Fetching deals...";
        m_translations["found_deals"] = "✅ Found %1 deals";
        m_translations["no_deals"] = "❌ No deals available";
        m_translations["error"] = "❌ Error: %1";
        m_translations["tab_deals"] = "🎮 Deals";
        m_translations["tab_support"] = "💖 Support";
        m_translations["tab_search"] = "🔍 Search";
        m_translations["tab_settings"] = "⚙️ Settings";
        m_translations["steam"] = "STEAM";
        m_translations["epic"] = "EPIC GAMES";
        m_translations["gog"] = "GOG";
        m_translations["free_section"] = "🎁 FREE";
        m_translations["sale_section"] = "💰 ON SALE";
        m_translations["no_offers"] = "No offers";
        m_translations["open_browser"] = "🌐 Open";
        m_translations["free"] = "FREE";
        m_translations["paid"] = "Paid";
        m_translations["support_header"] = "💖 Support the Project";
        m_translations["support_text"] = "This program was created to help you browse the best game deals and free titles from Steam, Epic Games, and GOG.\n\nIt's completely free and open-source! 🎮";
        m_translations["author"] = "Program author:";
        m_translations["donate_header"] = "🏦 Support development:";
        m_translations["bank"] = "🏦 ING Bank Śląski";
        m_translations["receiver"] = "Receiver: Zero";
        m_translations["title_transfer"] = "Title: GameRadar";
        m_translations["copy_account"] = "📋 Copy account number";
        m_translations["thanks"] = "Every donation, even symbolic, motivates further development!\nThank you for your support! 🙏";
        m_translations["settings_header"] = "⚙️ Settings";
        m_translations["language"] = "Language / Język:";
        m_translations["language_polish"] = "🇵🇱 Polski";
        m_translations["language_english"] = "🇬🇧 English";
        m_translations["currency_info"] = "Currency will be automatically changed to %1";
        m_translations["restart_info"] = "Changes will be applied after refreshing deals.";
        m_translations["session"] = "Session: %1";
        m_translations["search_header"] = "🔍 Search Game";
        m_translations["search_placeholder"] = "Enter game name...";
        m_translations["search_button"] = "🔍 Search";
        m_translations["search_info"] = "Search for a game and compare prices on Steam, Epic Games and GOG";
        m_translations["searching"] = "⏳ Searching...";
        m_translations["search_results"] = "Search results for: %1";
        m_translations["no_results"] = "Game not found: %1";
        m_translations["price_on"] = "Price on %1:";
        m_translations["not_found_on"] = "Not found on %1";
        m_translations["search_enter_name"] = "Enter game name to search";
    }
}

QString Translator::tr(const QString &key) const
{
    return m_translations.value(key, key);
}

QString Translator::currencySymbol() const
{
    return (m_currentLanguage == Polish) ? "zł" : "$";
}

double Translator::convertPrice(double priceUSD) const
{
    if (m_currentLanguage == Polish) {
        // Przeliczanie USD -> PLN
        // Kurs 4.2 PLN to przybliżona średnia różnicy cen Steam PL vs US
        // Steam stosuje regionalne ceny, często niższe niż czysty przelicznik walutowy
        // 
        // UWAGA: Pełna implementacja wymagałaby:
        // 1. Pobierania Steam App ID z CheapShark API
        // 2. Odpytywania Steam Store API z parametrem cc=pl (country code Poland)
        // 3. Cache cenowy aby nie odpytywać Steam API za każdym razem
        //
        // Obecne rozwiązanie (kurs ~4.2) daje przybliżone ceny polskiego Steam
        return priceUSD * 4.2;
    }
    return priceUSD;
}
