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

bool rs485EmpfangPruefen(const char* knotenId)
{
    static String empfang;

    while (Serial1.available() > 0)
    {
        char c = Serial1.read();

        if (c == '\n')
        {
            empfang.trim();

            bool erkannt = empfang == String("GET ") + knotenId;

            empfang = "";

            if (erkannt)
                return true;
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
    return false;
}