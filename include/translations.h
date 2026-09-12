#pragma once

struct Translations {
    const char* langName;
    const char* titleLang;
    const char* wifiConnectionTry;
    const char* hotspotConnectionTry;
    const char* networkConnected;
    const char* networkError;
    const char* manualTimeSet;
    const char* greetings1;
    const char* greetings21;
    const char* greetings22;
    const char* wifiConnectionTry;
    const char* hotspotConnectionTry;
    const char* networkConnected;
    const char* networkError;
    /*const char* titlePomodoro;
    const char* workTime;
    const char* breakTime;
    const char* activity;
    const char* statusBreak;
    const char* statusFocus;
    const char* activities[4];*/ // Study, Reading, Exercise, other <- to change
};

static const Translations LOCALES[3] = {
    //TO-DO: set fonts with special characters for each language
    //Polski
    {
        "Polski",
        "WYBIERZ JĘZYK",
        "Łączenie z Wi-Fi...",
        "Łączenie z Hotspotem...",
        "Połączono z siecią!",
        "Nie można połączyć z siecią :(",
        "Ustaw czas ręcznie",
        "Cześć!",
        "Będę Ci towarzyszyć", 
        "w kolejnym pięknym dniu!",
        /*/"POMODORO SETUP",
        "Praca:",
        "Przerwa:",
        "Tryb:",
        "PRZERWA",
        "SKUPIENIE",
        {"Nauka", "Czytanie", "Cwiczenia", "Praca"}*/
    },
    //English
    {
        "English",
        "SELECT LANGUAGE",
        "Connecting to Wi-Fi...",
        "Connecting to Hotspot...",
        "Connected to network!",
        "Failed to connect to network :(",
        "Set time manually",
        "Hello!",
        "I will accompany you",
        "in the next beautiful day!",
       /* "POMODORO SETUP",
        "Work:",
        "Break:",
        "Mode:",
        "BREAK",
        "FOCUS",
        {"Study", "Reading", "Exercise", "Work"}*/
    },
    //Deutsch
    {
        "Deutsch",
        "SPRACHE WÄHLEN",
        "Verbinden mit Wi-Fi...",
        "Verbinden mit Hotspot...",
        "Mit Netzwerk verbunden!",
        "Fehler beim Verbinden mit Netzwerk :(",
        "Zeit manuell einstellen",
        "Hallo!",
        "Ich werde Dir",
        "am nächsten schönen Tag begleiten!",
        /*"POMODORO SETUP",
        "Arbeit:",
        "Pause:",
        "Modus:",
        "PAUSE",
        "FOKUS",
        {"Lernen", "Lesen", "Sport", "Arbeit"}*/
    }
};