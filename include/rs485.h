#pragma once

void rs485Start();
void rs485Senden(const char* nachricht);
enum class Rs485Anfrage
{
    Keine,
    Alle,
    Mic,
    Klima,
    Info
};

Rs485Anfrage rs485EmpfangPruefen(const char* knotenId);