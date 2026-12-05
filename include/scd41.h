#pragma once
#include <stdint.h>

struct Scd41Werte
{
    uint16_t co2 = 0;
    float temperatur = 0;
    float feuchtigkeit = 0;
    bool gueltig = false;
};

Scd41Werte scd41LetzteWerte();

void scd41Start();
void scd41Lesen();
