#include "Funciones.h"

String ultimaAccion = "ninguna";

void enviarJSON(String estado, String uid, String nombres) {
  String fecha, hora;
  obtenerFechaHora(fecha,hora);
  StaticJsonDocument<200> doc;
  doc["nombreEquipo"] = "SYAJIACVPE";
  doc["Integrante"] = nombres;
  doc["id"] = uid;

  JsonArray evento = doc.createNestedArray("evento"); 
  JsonObject e1 = evento.createNestedObject();
  e1["accion"] = estado;
  e1["fecha"] = fecha;
  e1["hora"] = hora;
  
  enviarJson = "";
  serializeJson(doc, enviarJson); 
  serializeJson(doc, Serial);     
  Serial.println();
}

void manejarEvento(int idx) {
  Integrante &p = integrantes[idx];

// ===== Validaciones =====
  if (p.cicloCompleto) {
    enviarJSON("sin_pase", p.uid, nombres[idx]);
    setColor(0, 0, 0);
    return;
  }
  if (!p.dentro) {
    //Bloquea si la última acción global fue "entrada"
    if (ultimaAccion == "entrada") {
      enviarJSON("error_doble_entrada", p.uid, nombres[idx]);
      return;
    }
    // Entrada válida
    p.dentro = true;
    estadoTarjeta[idx] = DENTRO;
    ultimaAccion = "entrada";
    enviarJSON("entrada", p.uid, nombres[idx]);
    setColor(p.r, p.g, p.b);
  } else {
    // Bloquea si la última acción global fue "salida"
    if (ultimaAccion == "salida") {
      enviarJSON("error_doble_salida", p.uid, nombres[idx]);
      return;
    }
    // Salida válida
    p.dentro = false;
    estadoTarjeta[idx] = FUERA;
    ultimaAccion = "salida";
    enviarJSON("salida", p.uid, nombres[idx]);
    p.cicloCompleto = true;
  }
}