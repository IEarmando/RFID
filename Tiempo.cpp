#include "Tiempo.h"

const char* ntpServer = "pool.ntp.org"; //servidor
const long gmtOffset_sec = -21600;      // México
const int daylightOffset_sec = 0; 

void setupTime() {
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

void obtenerFechaHora(String &fecha, String &hora) {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    fecha = "00/00/0000";
    hora = "00:00:00";
    return;
  }

  char fechaStr[11]; // Guardar la fecha DD/MM/YYYY + \0
  char horaStr[9];
  strftime(fechaStr, sizeof(fechaStr), "%d/%m/%Y", &timeinfo);
  strftime(horaStr, sizeof(horaStr), "%H:%M:%S", &timeinfo);

  fecha = String(fechaStr);
  hora = String(horaStr);
}