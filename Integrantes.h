#ifndef INTEGRANTES_H
#define INTEGRANTES_H

#include <Arduino.h>

struct Integrante {
  String uid;
  int r, g, b;
  bool dentro;
  bool cicloCompleto;
};

extern Integrante integrantes[5];
extern String nombres[5];
extern int totalIntegrantes;

enum Estado {ESPERA, DENTRO, FUERA, SIN_PASE};
extern Estado estadoTarjeta[5];
extern String ultimaAccion;

#endif