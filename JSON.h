#ifndef JSON_H
#define JSON_H
#include <ArduinoJson.h>
#include "ledrgb.h"
#include "alarma.h"

extern Alarma sistema_alarma;

class factory_json {
  public: 
    String make_json(String fecha, String hora, LedRGB &led);
};

String factory_json::make_json(String fecha, String hora, LedRGB &led) {
  JsonDocument doc;
  String mensaje;

  doc["fecha"] = fecha;
  doc["hora"]  = hora;

  led.addToJson(doc);

  sistema_alarma.addToJson(doc);

  serializeJsonPretty(doc, Serial);
  serializeJson(doc, mensaje);

  return mensaje;
}

#endif