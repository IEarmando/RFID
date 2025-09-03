#include "Integrantes.h"

Integrante integrantes[] = {
  {"F3 73 26 1D", 79, 242, 46, false, false},
  {"83 E2 18 0E", 23, 35, 255, false, false},
  {"41 20 FE 65", 255, 23, 189, false, false},
  {"43 98 06 0E", 255, 112, 23, false, false},
  {"B1 F4 FC 65", 23, 145, 252, false, false}
};

String nombres[5] = {
  "Yarely Sandoval",
  "Edgar Palomares", 
  "Armando Ibarra",
  "Victor Carrillo",
  "Julio Anguiano"
};

int totalIntegrantes = sizeof(integrantes) / sizeof(integrantes[0]);
Estado estadoTarjeta[5];