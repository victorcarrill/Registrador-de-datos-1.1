#ifndef RTC_H
#define RTC_H

#include "RTClib.h"
RTC_DS1307 rtc;

class reloj {
  public: 
    void init(void);
    String get_date(char);
    String get_time(void);
    char regresacaracter(byte);
};

void reloj::init(void) {
  if (!rtc.begin()) {
    Serial.println("RTC no encontrado");
  }  
} 

String reloj::get_date(char caracter) {
  DateTime now = rtc.now();
  String fecha = "";
  if (now.day() < 10) fecha += '0';
  fecha += String(now.day()) + caracter;
  if (now.month() < 10) fecha += '0';
  fecha += String(now.month()) + caracter;
  fecha += String(now.year());
  return fecha;
}

String reloj::get_time() {
  DateTime now = rtc.now();
  String tiempo = "";
  if (now.hour() < 10) tiempo += '0';
  tiempo += String(now.hour()) + ":";
  if (now.minute() < 10) tiempo += '0';
  tiempo += String(now.minute()) + ":";
  if (now.second() < 10) tiempo += '0';
  tiempo += String(now.second());
  return tiempo;
}

char reloj::regresacaracter(byte numero){
  if(numero < 10) return '0';
  return 0;
}

#endif