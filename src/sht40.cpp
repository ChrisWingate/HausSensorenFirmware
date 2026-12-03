#include "sht40.h"

#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t SENSOR_ADDR = 0x44;

static Sht40Werte letzteWerte;

void sht40Lesen()
{
    Wire.beginTransmission(SENSOR_ADDR);
    Wire.write(0xFD);

    if (Wire.endTransmission() != 0)
    {
        Serial.println("Sensor antwortet nicht.");
        delay(2000);
        return;
    }

    delay(20);

    if (Wire.requestFrom(SENSOR_ADDR, (uint8_t)6) != 6)
    {
        Serial.println("Fehler beim Lesen");
        delay(2000);
        return;
    }

    uint16_t rawTemp = Wire.read() << 8;
    rawTemp |= Wire.read();
    Wire.read();

    uint16_t rawHumidity = Wire.read() << 8;
    rawHumidity |= Wire.read();
    Wire.read();

    float temperatur = -45.0f + 175.0f * rawTemp / 65535.0f;
    float feuchtigkeit = -6.0f + 125.0f * rawHumidity / 65535.0f;
    feuchtigkeit = constrain(feuchtigkeit, 0.0f, 100.0f);

    letzteWerte = {temperatur, feuchtigkeit, true};

    // Serial.printf("Temperatur: %.2f | Luftfeuchtigkeit: %.1f %%\n", temperatur, feuchtigkeit);
}

Sht40Werte sht40LetzteWerte()
{
    return letzteWerte;
}