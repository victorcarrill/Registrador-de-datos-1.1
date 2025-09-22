#ifndef LEDRGB_H
#define LEDRGB_H

#include <Arduino.h>
#include <ArduinoJson.h>

#define LED_R 32
#define LED_G 33
#define LED_B 25

class LedRGB {
  private:
    String estado_led;
    String color_del_led;
    String ultimo_estado;

    void setColor(bool r, bool g, bool b) {
      digitalWrite(LED_R, r ? HIGH : LOW);
      digitalWrite(LED_G, g ? HIGH : LOW);
      digitalWrite(LED_B, b ? HIGH : LOW);
    }

  public:
    void init() {
      pinMode(LED_R, OUTPUT);
      pinMode(LED_G, OUTPUT);
      pinMode(LED_B, OUTPUT);
      setColor(false, false, false);
      ultimo_estado = "";
      estado_led = "apagado";
      color_del_led = "apagado";
    }

    void setEstado(String nuevo_estado) {
      nuevo_estado.trim();
      nuevo_estado.toLowerCase();
      estado_led = nuevo_estado;

      if (nuevo_estado == "sin conexion") {
        setColor(true, false, false);
        color_del_led = "rojo";
      } else if (nuevo_estado == "wifi conectado") {
        setColor(false, false, true);
        color_del_led = "azul";
      } else if (nuevo_estado == "mqtt conectado") {
        setColor(false, true, false);
        color_del_led = "verde";
      } else {
        setColor(false, false, false);
        color_del_led = "apagado";
      }

      ultimo_estado = estado_led;
    }

    void addToJson(JsonDocument &doc) {
      doc["estado_led"]   = estado_led;
      doc["color_del_led"] = color_del_led;
    }

    String getUltimoEstado() {
      return ultimo_estado;
    }

      String getColor() {
      return color_del_led;
    }
};

#endif