#ifndef IR_BUZZER_H
#define IR_BUZZER_H

#include <Arduino.h>
#define DECODE_NEC
#include <IRremote.hpp>

#define BUZZER 19
#define IR_RECEIVE_PIN 13

class IR_Buzzer {
  public:
    void init() {
      pinMode(BUZZER, OUTPUT);
      digitalWrite(BUZZER, LOW);
      IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);
      Serial.println(F("Control remoto NEC listo en ESP32"));
    }

    bool available() {
      return IrReceiver.decode();
    }

    uint32_t getCommand() {
      uint32_t cmd = IrReceiver.decodedIRData.command;
      IrReceiver.resume();
      return cmd;
    }

    void buzzerOn() {
      digitalWrite(BUZZER, HIGH);
    }

    void buzzerOff() {
      digitalWrite(BUZZER, LOW);
    }
};

#endif