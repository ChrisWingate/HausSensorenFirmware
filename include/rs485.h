#pragma once

void rs485Start();
void rs485Senden(const char* nachricht);
bool rs485EmpfangPruefen(const char* knotenId);