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
        rs485Senden("Hallo über den RS485!");
    }
    

}