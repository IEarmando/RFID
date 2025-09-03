#include "MqttConfig.h"

const char* mqtt_server = "test.mosquitto.org";
const int mqtt_port = 1883;
const char* topic = "SYAJIACVPE/topic"; 

WiFiClient espClient;
PubSubClient client(espClient);
String enviarJson;

void reconnect() {
  while (!client.connected()) {
    Serial.print("Intentando conexión MQTT...");
    String clientId = "esp32Test-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println(" Conectado!");
    } else {
      Serial.print(" Falló, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setupMQTT() {
  client.setServer(mqtt_server, mqtt_port);
  client.setBufferSize(400);
  reconnect();
}

void publicarMQTT() {
  if (enviarJson.length() > 0) {
    client.publish(topic, enviarJson.c_str());
    Serial.println("Publicado en " + String(topic));
  }
}