#include "WifiConfig.h"

const char* ssid = "Redmi Note 13 Pro 5G"; 
const char* password = "Tamales09";

void conectarWiFi() {
  Serial.print("Conectando a WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Conectado!");
  Serial.print("IP local: ");
  Serial.println(WiFi.localIP());
}