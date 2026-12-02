#include "rs485.h"
#include <Arduino.h>

void rs485Start()
{
    Serial1.begin(9600, SERIAL_8N1, 16, 17);
}

void rs485Senden(const char* nachricht)
{
    Serial1.println(nachricht);
}