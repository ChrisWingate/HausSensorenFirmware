#include <Arduino.h>
#include <Wire.h>
#include "mikrofon.h"
#include "scd41.h"
#include "sht40.h"
#include "rs485.h"

#ifdef KNOTEN_ZIMMER02
constexpr char KNOTEN_ID[] = "zimmer02";
#else
constexpr char KNOTEN_ID[] = "zimmer01";
#endif
constexpr unsigned long SHT40_INVERAL_MS = 3000;
constexpr unsigned long SCD41_INTERVAL_MS = 6000;

static void mikrofonWerteSenden()
{
    int micPegel = mikrofonMaximumAbholen();
    float micFrequenz = mikrofonFrequenzAbholen();

    char micFreq[20];
    char json[128];

    dtostrf(micFrequenz, 0, 0, micFreq);

    int laenge = sniprintf(json, sizeof(json),
                           "{\"node\":\"%s\","
                           "\"type\":\"mic\","
                           "\"mic_level\":%d,"
                           "\"mic_freq_hz\":%s}",
                           KNOTEN_ID, micPegel, micFreq);
    if (laenge < 0 || laenge >= sizeof(json))
        return;
    rs485Senden(json);
}

static void klimaWerteSenden()
{
    auto klima = sht40LetzteWerte();
    auto scd = scd41LetzteWerte();

    if (klima.gueltig && scd.gueltig)
    {
        char temperatur[20];
        char feuchtigkeit[20];
        char scdTemperatur[20];
        char scdFeuchtigkeit[20];
        char json[256];

        dtostrf(klima.temperatur, 0, 2, temperatur);
        dtostrf(klima.feuchtigkeit, 0, 1, feuchtigkeit);
        dtostrf(scd.temperatur, 0, 2, scdTemperatur);
        dtostrf(scd.feuchtigkeit, 0, 1, scdFeuchtigkeit);

        int laenge = sniprintf(json, sizeof(json),
                  "{\"node\":\"%s\","
                  "\"type\":\"klima\","
                  "\"temp_c\":%s,"
                  "\"rh_pct\":%s,"
                  "\"co2_ppm\":%u,"
                  "\"scd_temp_c\":%s,"
                  "\"scd_rh_pct\":%s}",
                  KNOTEN_ID,
                  temperatur,
                  feuchtigkeit,
                  scd.co2,
                  scdTemperatur,
                  scdFeuchtigkeit);

        if (laenge < 0 || static_cast<size_t>(laenge) >= sizeof(json))
            return;
        // Serial.println(json);
        rs485Senden(json);
    }
}

void setup()
{
    Serial.begin(115200);
    rs485Start();
    delay(1000);

    Wire.begin(8, 9);
    mikrofonStart();
    scd41Start();
}

static void messwerteSenden()
{
    auto klima = sht40LetzteWerte();
    auto scd = scd41LetzteWerte();

    if (klima.gueltig && scd.gueltig)
    {
        int micPegel = mikrofonMaximumAbholen();
        float micFrequenz = mikrofonFrequenzAbholen();

        char micFreq[20];
        char temperatur[20];
        char feuchtigkeit[20];
        char scdTemperatur[20];
        char scdFeuchtigkeit[20];
        char json[256];

        dtostrf(micFrequenz, 0, 0, micFreq);
        dtostrf(klima.temperatur, 0, 2, temperatur);
        dtostrf(klima.feuchtigkeit, 0, 1, feuchtigkeit);
        dtostrf(scd.temperatur, 0, 2, scdTemperatur);
        dtostrf(scd.feuchtigkeit, 0, 1, scdFeuchtigkeit);

        sniprintf(json, sizeof(json),
                  "{\"node\":\"%s\","
                  "\"temp_c\":%s,"
                  "\"rh_pct\":%s,"
                  "\"co2_ppm\":%u,"
                  "\"scd_temp_c\":%s,"
                  "\"scd_rh_pct\":%s,"
                  "\"mic_level\":%d,"
                  "\"mic_freq_hz\":%s}",
                  KNOTEN_ID,
                  temperatur,
                  feuchtigkeit,
                  scd.co2,
                  scdTemperatur,
                  scdFeuchtigkeit,
                  micPegel,
                  micFreq);

        // Serial.println(json);
        rs485Senden(json);
    }
}

static void infoSenden()
{
    char json[96];
    sniprintf(
        json,
        sizeof(json),
        "{\"node\":\"%s\",\"type\":\"info\",\"status\":\"ok\"}",
        KNOTEN_ID
    );
    rs485Senden(json);
}

void loop()
{
    switch (rs485EmpfangPruefen(KNOTEN_ID))
    {
    case Rs485Anfrage::Alle:
        messwerteSenden();
        break;
    case Rs485Anfrage::Mic:
        mikrofonWerteSenden();
        break;
    case Rs485Anfrage::Klima:
        klimaWerteSenden();
        break;
    case Rs485Anfrage::Keine:
        break;
    case Rs485Anfrage::Info:
        infoSenden();
        break;
    }

    mikrofonAktualisieren();

    static unsigned long letzteCo2 = 0;
    if (millis() - letzteCo2 >= SCD41_INTERVAL_MS)
    {
        letzteCo2 = millis();
        scd41Lesen();
    }

    static unsigned long letzteTemp = 0;
    if (millis() - letzteTemp >= SHT40_INVERAL_MS)
    {
        letzteTemp = millis();
        sht40Lesen();
    }
}