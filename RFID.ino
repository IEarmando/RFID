#include "WifiConfig.h"
#include "MqttConfig.h"
#include "Tiempo.h"
#include "RfidConfig.h"
#include "LedConfig.h"
#include "Integrantes.h"
#include "Funciones.h"

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();

  setupTime();
  
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  
  setColor(255, 255, 255);

  for (int i = 0; i < totalIntegrantes; i++) {
    estadoTarjeta[i] = ESPERA;
  }
  
  Serial.println("Sistema listo. Acerque una tarjeta...");

  conectarWiFi();
  setupMQTT();
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial()) return;

  String uidLeido = getUID();
  Serial.print("UID detectado: ");
  Serial.println(uidLeido);

  bool encontrada = false;
  for (int i = 0; i < totalIntegrantes; i++) {
    if (uidLeido == integrantes[i].uid) {
      encontrada = true;
      manejarEvento(i);
      break;
    }
  }

  if (!encontrada) {
    enviarJSON("rechazada", uidLeido, "Desconocido");
    setColor(0, 255, 255);
  }

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  if (!client.connected()) reconnect();
  client.loop();

  publicarMQTT();
}