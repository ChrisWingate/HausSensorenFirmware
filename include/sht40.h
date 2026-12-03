#pragma once

void sht40Lesen();
struct Sht40Werte 
{
    float temperatur = 0;
    float feuchtigkeit = 0;
    bool gueltig = false;
};

Sht40Werte sht40LetzteWerte();