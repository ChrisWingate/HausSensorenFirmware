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

Rs485Anfrage rs485EmpfangPruefen(const char* knotenId)
{
    static String empfang;

    while (Serial1.available() > 0)
    {
        char c = Serial1.read();

        if (c == '\n')
        {
            empfang.trim();

            String basis = String("GET ") + knotenId;
            Rs485Anfrage anfrage = Rs485Anfrage::Keine;

            Serial.printf("empfangen:<%s>\n", empfang.c_str());

            if (empfang == basis)
                anfrage = Rs485Anfrage::Alle;
            else if (empfang == basis + " MIC")
                anfrage = Rs485Anfrage::Mic;
            else if (empfang == basis + " KLIMA")
                anfrage = Rs485Anfrage::Klima;
            else if (empfang == basis + " INFO")
                anfrage = Rs485Anfrage::Info;
            
            empfang = "";

            if (anfrage != Rs485Anfrage::Keine)
                return anfrage;
        }
        else if (empfang.length() < 40)
        {
            empfang += c;
        }
        else
        {
            empfang = "";
        }
    }
    return Rs485Anfrage::Keine;
}