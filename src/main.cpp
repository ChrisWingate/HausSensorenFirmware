#include <Arduino.h>
#include <Wire.h>
#include "mikrofon.h"
#include "scd41.h"
#include "sht40.h"
#include "rs485.h"

void setup() {
    Serial.begin(115200);
    rs485Start();
    delay(1000);

    Wire.begin(8,9);
    mikrofonStart();
    scd41Start();
}

void loop() {
    mikrofonAktualisieren();
    scd41Lesen();
  
    static unsigned long letzteTemp = 0;
    if (millis() - letzteTemp >= 3000)
    {
        letzteTemp = millis();
        sht40Lesen();

        auto klima = sht40LetzteWerte();

        if (klima.gueltig)
        {
            Serial.printf("Temperatur: %.2f | Feuchte: %.1f\n", klima.temperatur, klima.feuchtigkeit);
        }
    }

    static unsigned long letzterPegel = 0;
    if (millis() - letzterPegel >= 1000)
    {
        letzterPegel = millis();
        Serial.printf("Mikrofon: %d\n", mikrofonMaximumAbholen());
        Serial.printf("Dominante Frequenz: %.0f Hz\n", mikrofonFrequenzAbholen());
    }

    static unsigned long letzteUebertragung = 0;
    if (millis() - letzteUebertragung >= 2000)
    {
        letzteUebertragung = millis();
        auto klima = sht40LetzteWerte();

        if (klima.gueltig)
        {
            char temperatur[20];
            char feuchtigkeit[20];
            char json[128];

            dtostrf(klima.temperatur, 0, 2, temperatur);
            dtostrf(klima.feuchtigkeit, 0, 1, feuchtigkeit);

            sniprintf(json, sizeof(json),"{\"node\":\"zimmer01\",\"temp_c\":%s,\"rh_pct\":%s}",temperatur, feuchtigkeit);

            rs485Senden(json);
        }
    }
    

}