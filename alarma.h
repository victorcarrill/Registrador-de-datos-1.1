#ifndef ALARMA_H
#define ALARMA_H

#include <Arduino.h>
#include <ArduinoJson.h>
#include "rtc.h"
#include "ir_buzzer.h"

extern reloj wenger;

class Alarma {
  private:
    IR_Buzzer irb;

    int alarma_activa = -1;
    bool alarma_sonando = false;
    bool bloqueo_botones[7] = {false,false,false,false,false,false,false};
    bool buzzer_apagado_mensaje_mostrado = false;

    uint32_t ultimo_cmd = 0;

    String boton_presionado = "";
    String nombre_alarma = "";
    String estado_buzzer = "Apagado";
    String fecha_cambio = "";
    String hora_cambio = "";
    String cambio_de_estado = "";

    int prev_numero = -1;
    String prev_nombre = "";
    int nuevo_numero = -1;
    String nuevo_nombre = "";
    bool es_flecha = false;
    String direccion_flecha = "";

    const char* nombres_alarmas[10] = {
      "Alarma constante", "Alarma rápida", "Patrón sospecha",
      "Sirena policía", "Patrón triple", "Ambulancia",
      "Alarma incendio", "Intermitente", "Largo–corto–largo", "Morse SOS"
    };

    const uint16_t botones_hex[10] = {0x19,0x45,0x46,0x47,0x44,0x40,0x43,0x07,0x15,0x09};

    void actualizarCambioDeEstado(bool buzzerCambio) {
      if (buzzerCambio) {
        cambio_de_estado = "buzzer y sensor infrarrojo";
      } else {
        cambio_de_estado = "sensor infrarrojo";
      }
    }

  public:
    void init() {
      irb.init();
      bloqueo_botones[2] = bloqueo_botones[3] = bloqueo_botones[4] = true;
    }

    void loop() {
      if (irb.available()) {
        uint32_t cmd = irb.getCommand();
        if (cmd == 0xFFFFFFFFu) cmd = ultimo_cmd;
        else ultimo_cmd = cmd;

        procesarBoton((uint16_t)cmd);
      }

      if (alarma_sonando) {
        sonarAlarma(alarma_activa);
      }
    }

    void procesarBoton(uint16_t cmd) {
      for (int i=0;i<10;i++){
        if (cmd == botones_hex[i]){
          bool antes_sonando = alarma_sonando;

          if (!alarma_sonando || alarma_activa != i){
            alarma_activa = i;
            alarma_sonando = true;
            for(int b=0;b<7;b++) bloqueo_botones[b] = false;

            boton_presionado = String(i);
            nombre_alarma   = nombres_alarmas[i];

            estado_buzzer   = "Encendido";

            fecha_cambio = wenger.get_date('/');
            hora_cambio  = wenger.get_time();

            bool buzzerCambio = !antes_sonando;
            actualizarCambioDeEstado(buzzerCambio);

            buzzer_apagado_mensaje_mostrado = false;
            es_flecha = false;
          }
          return;
        }
      }

      switch(cmd){
        case 0x1C:
          if(alarma_sonando && !buzzer_apagado_mensaje_mostrado){
            alarma_sonando = false;
            irb.buzzerOff();
            boton_presionado = "OK";
            nombre_alarma = "Sin alarma";
            estado_buzzer = "Apagado";
            fecha_cambio = wenger.get_date('/');
            hora_cambio  = wenger.get_time();

            actualizarCambioDeEstado(true);

            bloqueo_botones[2] = bloqueo_botones[3] = bloqueo_botones[4] = true;
            buzzer_apagado_mensaje_mostrado = true;
            alarma_activa = -1;
            es_flecha = false;
          }
          break;

        case 0x5A:
          if(alarma_sonando && !bloqueo_botones[3]){
            int prev = alarma_activa;
            alarma_activa = (alarma_activa+1)%10;

            prev_numero = prev;
            prev_nombre = nombres_alarmas[prev];
            nuevo_numero = alarma_activa;
            nuevo_nombre = nombres_alarmas[alarma_activa];
            es_flecha = true;
            direccion_flecha = "derecha";

            boton_presionado = "Flecha_derecha";
            estado_buzzer   = "Encendido";
            fecha_cambio = wenger.get_date('/');
            hora_cambio  = wenger.get_time();

            actualizarCambioDeEstado(false);
          }
          break;

        case 0x08:
          if(alarma_sonando && !bloqueo_botones[2]){
            int prev = alarma_activa;
            alarma_activa = (alarma_activa+9)%10;

            prev_numero = prev;
            prev_nombre = nombres_alarmas[prev];
            nuevo_numero = alarma_activa;
            nuevo_nombre = nombres_alarmas[alarma_activa];
            es_flecha = true;
            direccion_flecha = "izquierda";

            boton_presionado = "Flecha_izquierda";
            estado_buzzer   = "Encendido";
            fecha_cambio = wenger.get_date('/');
            hora_cambio  = wenger.get_time();

            actualizarCambioDeEstado(false);
          }
          break;

        default: break;
      }
    }

    void sonarAlarma(int num){
      switch(num){
        case 0: irb.buzzerOn(); delay(500); irb.buzzerOff(); delay(500); break;
        case 1: irb.buzzerOn(); delay(100); irb.buzzerOff(); delay(100); break;
        case 2: irb.buzzerOn(); delay(200); irb.buzzerOff(); delay(100);
                irb.buzzerOn(); delay(800); irb.buzzerOff(); delay(500); break;
        case 3: irb.buzzerOn(); delay(300); irb.buzzerOff(); delay(300); break;
        case 4: for(int i=0;i<3;i++){irb.buzzerOn(); delay(200); irb.buzzerOff(); delay(200);} break;
        case 5: irb.buzzerOn(); delay(600); irb.buzzerOff(); delay(100);
                irb.buzzerOn(); delay(300); irb.buzzerOff(); delay(700); break;
        case 6: irb.buzzerOn(); delay(1000); irb.buzzerOff(); delay(300); break;
        case 7: irb.buzzerOn(); delay(150); irb.buzzerOff(); delay(150); break;
        case 8: irb.buzzerOn(); delay(600); irb.buzzerOff(); delay(200);
                irb.buzzerOn(); delay(200); irb.buzzerOff(); delay(200);
                irb.buzzerOn(); delay(600); irb.buzzerOff(); delay(500); break;
        case 9: for(int i=0;i<3;i++){irb.buzzerOn(); delay(200); irb.buzzerOff(); delay(200);}
                for(int i=0;i<3;i++){irb.buzzerOn(); delay(600); irb.buzzerOff(); delay(200);}
                for(int i=0;i<3;i++){irb.buzzerOn(); delay(200); irb.buzzerOff(); delay(200);} break;
        default: break;
      }
    }

    void addToJson(JsonDocument &doc) {
      if (boton_presionado != "") {
        doc["Boton_presionado"] = boton_presionado;
        doc["Buzzer"] = estado_buzzer;
        if (fecha_cambio != "") {
          doc["fecha_cambio"] = fecha_cambio;
          doc["hora_cambio"] = hora_cambio;
          doc["cambio_de_estado"] = cambio_de_estado;
        }

        if (es_flecha) {
          doc["numero_de_alarma_anterior"] = prev_numero;
          doc["nombre_de_alarma_anterior"] = prev_nombre;
          if (direccion_flecha == "derecha") {
            doc["numero_de_alarma_movida_a_la_derecha"] = nuevo_numero;
            doc["nombre_de_alarma_movida_a_la_derecha"] = nuevo_nombre;
          } else if (direccion_flecha == "izquierda") {
            doc["numero_de_alarma_movida_a_la_izquierda"] = nuevo_numero;
            doc["nombre_de_alarma_movida_a_la_izquierda"] = nuevo_nombre;
          }
        } else {
          doc["Alarma"] = nombre_alarma;
        }
      }
    }
        String getUltimoBoton() {
      return boton_presionado;
    }

    String getEstadoBuzzer() {
      return estado_buzzer;
    }
};

#endif