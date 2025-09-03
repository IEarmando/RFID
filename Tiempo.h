#ifndef TIEMPO_H
#define TIEMPO_H

#include "Time.h"
#include <Arduino.h>

extern const char* ntpServer;
extern const long gmtOffset_sec; // GMT-6
extern const int daylightOffset_sec; // Verano

void setupTime();
void obtenerFechaHora(String &fecha, String &hora);

#endif