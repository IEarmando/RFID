#ifndef MQTT_CONFIG_H
#define MQTT_CONFIG_H

#include <PubSubClient.h>
#include <WiFi.h>

extern const char* mqtt_server;
extern const int mqtt_port;
extern const char* topic;

extern WiFiClient espClient;
extern PubSubClient client;
extern String enviarJson;

void reconnect();
void setupMQTT();
void publicarMQTT();

#endif