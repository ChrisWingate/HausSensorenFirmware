#include "scd41.h"

#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t SCD41 = 0x62;
static Scd41Werte letzteWerte;

void scd41Start() {
    Wire.beginTransmission(SCD41);
    Wire.write(0x21);
    Wire.write(0xB1);
    Serial.println(Wire.endTransmission() == 0 ? "SCD41 gestartet" : "SCD41 Startfehler");
}

void scd41Lesen() {
    static unsigned long zuletzt = 0;

    if (millis() - zuletzt < 6000) return;
    zuletzt = millis();

    letzteWerte.gueltig = false;

    Wire.beginTransmission(SCD41);
    Wire.write(0xEC);
    Wire.write(0x05);

    if (Wire.endTransmission() != 0) return;
    delay(1);

    if (Wire.requestFrom(SCD41, (uint8_t)9) != 9) {
        Serial.println("SCD41: keine Messwerte");
        return;
    }

    uint16_t co2 = (Wire.read() << 8) | Wire.read();
    Wire.read();
    uint16_t rawTemp = (Wire.read() << 8) | Wire.read();
    Wire.read();
    uint16_t rawHumidity = (Wire.read() << 8) | Wire.read();
    Wire.read();

    float temperatur = -45.0f + 175.0f * rawTemp / 65535.0f;
    float feuchtigkeit = 100.0f * rawHumidity / 65535.0f;
    feuchtigkeit = constrain(feuchtigkeit, 0.0f, 100.0f);

    letzteWerte = {co2, temperatur, feuchtigkeit, true};
    Serial.printf("CO2: %u ppm\n", co2);
    Serial.print(temperatur, 2);
}

Scd41Werte scd41LetzteWerte()
{
    return letzteWerte;
}