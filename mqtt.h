#ifndef MQTT_H
#define MQTT_H
#include <WiFi.h>
WiFiClient ESP32_WIFI;
#include "PubSubClient.h"
PubSubClient client(ESP32_WIFI);

#define HOTSPOT_WIFI  "1"
#define HOTSPOT_PWD   "1"

#define MQTT_SERVER   "test.mosquitto.org"
#define MQTT_PORT     1883
#define TXTOPIC       "/TX_datalogger"
#define RXTOPIC       "/RX_ESLI"
#define RXTOPIC1      "/Esli"

class MQTT {
  public:
    void subscribe_MQTT(void);
    void publish_MQTT(String msg);
    void reconnect_MQTT(void);
    void setup_WiFi(void);
    void set_MQTT_server(void);
    void set_MQTT_callback(void);
    static void callback(char*, byte*, unsigned int);
};

void MQTT::set_MQTT_server(void) {
  client.setServer(MQTT_SERVER, MQTT_PORT);
}

void MQTT::set_MQTT_callback(void) {
  client.setCallback(this->callback);
}

void MQTT::subscribe_MQTT(void) {
  client.subscribe(RXTOPIC);
}

void MQTT::publish_MQTT(String msg) {
  Serial.println(F("Publicando información"));
  client.publish(TXTOPIC, msg.c_str());
}

void MQTT::reconnect_MQTT(void) {
  if (!client.connected()) {
    Serial.print(F("Intentando reconectar MQTT... "));
    if (client.connect("Client_victor02399392289victor")) {
      Serial.println(F("Conectado"));
      subscribe_MQTT();
    } else {
      Serial.print(F("Error de conexión: "));
      Serial.println(client.state());
    }
  }
  client.loop();
}

void MQTT::setup_WiFi(void) {
  Serial.println(F("Conectando a WiFi..."));
  WiFi.begin(HOTSPOT_WIFI, HOTSPOT_PWD);
}


void MQTT::callback(char* topic, byte* message, unsigned int length) {
  Serial.print(F("Ha llegado un mensaje de: "));
  Serial.println(topic);
  String messageTemp;
  for (int i = 0; i < length; i++) {
    messageTemp += (char)message[i];
  }
  Serial.println(messageTemp);
}
#endif