#include "actuadores.h"
#include "rtc.h"
#include "JSON.h"
#include "sensor.h"
#include "microsd.h"
#include "mqtt.h"
#include "ledrgb.h"
#include "alarma.h"

sensor sen;
reloj wenger;
factory_json fac;
actuador act;
MicroSD msd;
MQTT mq;
LedRGB led;
Alarma sistema_alarma;

#include "Tasks.h"
millis_tasks rtos;

char daysOfTheWeek[7][12] = {
  "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
};

void setup() {
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();
  wenger.init();
  sen.init();
  msd.MicroSD_init();
  act.lcd_init();
  led.init();
  sistema_alarma.init();

  mq.setup_WiFi();          
  mq.set_MQTT_server();
  mq.set_MQTT_callback();
}

void loop() {
  sistema_alarma.loop();

  rtos.actualizar_tareas();

  rtos.tarea_rtos();
  rtos.tarea_msd();
  rtos.tarea_mqtt();
  rtos.tarea_LED();
}