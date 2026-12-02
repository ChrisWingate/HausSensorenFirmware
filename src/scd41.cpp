#include "scd41.h"

#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t SCD41 = 0x62;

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

    // restliche Bytes verwerfen
    for (int i = 0; i < 7; i++)
    {
        Wire.read();
    }
    Serial.printf("CO2: %u ppm\n", co2);
}