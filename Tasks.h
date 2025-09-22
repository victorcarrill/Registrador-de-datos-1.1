#ifndef Tasks_h
#define Tasks_h

#include <Arduino.h>
#include <WiFi.h>
#include "mqtt.h"

extern MicroSD msd;
extern factory_json fac;
extern reloj wenger;
extern LedRGB led;
extern MQTT mq;
extern PubSubClient client;
extern actuador act;
extern Alarma sistema_alarma;

#define TIEMPO1 1000
#define TIEMPO2 2000
#define TIEMPO3 3000
#define TIEMPO_RTS 1000
#define TIEMPO_MQTT 10000
#define TIEMPO_MSD 5000
#define TIEMPO_LED 1000

class millis_tasks {
  public:
    uint64_t tiempo_anterior1 = 0;
    uint64_t tiempo_anterior2 = 0;
    uint64_t tiempo_anterior3 = 0;
    uint64_t tiempo_anterior_rts = 0;
    uint64_t tiempo_anterior_mqtt = 0;
    uint64_t tiempo_anterior_msd = 0;
    uint64_t tiempo_anterior_led = 0;
    uint64_t tiempo_actual = 0;

    int pantalla_actual = 0;

    void tarea1(void);
    void tarea2(void);
    void tarea3(void);
    void tarea_rtos(void);
    void tarea_msd(void);
    void tarea_mqtt(void);
    void tarea_LED(void);
    void actualizar_tareas(void);
};

void millis_tasks::tarea_rtos(void) {
  if ((tiempo_actual - tiempo_anterior_rts) >= TIEMPO_RTS) {
    switch (pantalla_actual) {
      case 0:
        act.lcd_imprimir(wenger.get_date('/'), wenger.get_time());
        break;

      case 1:
        act.lcd_imprimir(sistema_alarma.getUltimoBoton(),
                         "Buzzer:" + sistema_alarma.getEstadoBuzzer());
        break;

      case 2:
        act.lcd_imprimir(led.getUltimoEstado(),
                         "Color: " + led.getColor());
        break;
    }

    pantalla_actual = (pantalla_actual + 1) % 3;
    tiempo_anterior_rts = tiempo_actual;
  }
}


void millis_tasks::tarea_msd(void) {
  if ((tiempo_actual - tiempo_anterior_msd) >= TIEMPO_MSD) {
    Serial.println("5.- Ejecutando tarea MSD");

    String fecha = wenger.get_date('/');
    String hora  = wenger.get_time();

    msd.updateFilename(fecha);

    String msg = fac.make_json(fecha, hora, led);

    msd.SaveFile(msg);

    Serial.println(msg);

    mq.publish_MQTT(msg);

    tiempo_anterior_msd = tiempo_actual;
  }
}

void millis_tasks::tarea_mqtt(void) {
  if ((tiempo_actual - tiempo_anterior_mqtt) >= TIEMPO_MQTT) {
    Serial.println("6.- Ejecutando tarea MQTT");

    mq.reconnect_MQTT();

    String msg = fac.make_json(wenger.get_date('/'), wenger.get_time(), led);
    mq.publish_MQTT(msg);

    tiempo_anterior_mqtt = tiempo_actual;
  }
}

void millis_tasks::tarea_LED(void) {
    uint64_t ahora = millis();

    if ((ahora - tiempo_anterior_led) >= TIEMPO_LED) {
        String nuevo_estado;

        if (WiFi.status() != WL_CONNECTED) {
            nuevo_estado = "sin conexion";
        }
        else if (!client.connected()) {
            nuevo_estado = "wifi conectado";
        }
        else {
            nuevo_estado = "mqtt conectado";
        }

        if (nuevo_estado != led.getUltimoEstado()) {
            led.setEstado(nuevo_estado);
        }

        tiempo_anterior_led = ahora;
    }
}

void millis_tasks::actualizar_tareas(void) {
  tiempo_actual = millis();
}

#endif