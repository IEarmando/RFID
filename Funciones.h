#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <ArduinoJson.h>
#include "Tiempo.h"
#include "MqttConfig.h"
#include "LedConfig.h"
#include "Integrantes.h"

void enviarJSON(String estado, String uid, String nombres);
void manejarEvento(int idx);

#endif