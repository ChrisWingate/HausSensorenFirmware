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

    // static unsigned long letzterPegel = 0;
    // if (millis() - letzterPegel >= 1000)
    // {
    //     letzterPegel = millis();
    //     Serial.printf("Mikrofon: %d\n", mikrofonMaximumAbholen());
    //     Serial.printf("Dominante Frequenz: %.0f Hz\n", mikrofonFrequenzAbholen());
    // }

    static unsigned long letzteUebertragung = 0;
    if (millis() - letzteUebertragung >= 2000)
    {
        letzteUebertragung = millis();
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
                "{\"node\":\"zimmer01\","
                "\"temp_c\":%s,"
                "\"rh_pct\":%s,"
                "\"co2_ppm\":%u,"
                "\"scd_temp_c\":%s,"
                "\"scd_rh_pct\":%s,"
                "\"mic_level\":%d,"
                "\"mic_freq_hz\":%s}",
                temperatur, 
                feuchtigkeit, 
                scd.co2, 
                scdTemperatur, 
                scdFeuchtigkeit, 
                micPegel, 
                micFreq);

            Serial.println(json);
            rs485Senden(json);
        }
    }
    

}