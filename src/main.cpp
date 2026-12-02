#include <Arduino.h>
#include <Wire.h>
#include "mikrofon.h"
#include "scd41.h"
#include "sht40.h"

void setup() {
  Serial.begin(115200);
  Serial1.begin(9000, SERIAL_8N1, 16, 17);

  delay(1000);

  Wire.begin(8,9);

  mikrofonStart();
  scd41Start();
}

void loop() {
  sht40Lesen();
  scd41Lesen();
  int maxPegel = 0;
  unsigned long start = millis();

  while (millis() - start < 2000)
  {
    int pegel = mikrofonPegel();

    if(pegel > maxPegel)
      maxPegel = pegel;
  }

  Serial.printf("Mikrofon Maximum: %d\n", maxPegel);

  Serial1.println("Hallo über CAT");
}