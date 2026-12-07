#include <Arduino.h>
#include <Wire.h>
#include "mikrofon.h"
#include "scd41.h"
#include "sht40.h"
#include "rs485.h"

constexpr char KNOTEN_ID[] = "zimmer01";
constexpr unsigned long SHT40_INVERAL_MS = 3000;
constexpr unsigned long SCD41_INTERVAL_MS = 6000;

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

void loop()
{
    if (rs485EmpfangPruefen(KNOTEN_ID))
    {
        messwerteSenden();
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