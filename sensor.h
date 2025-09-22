#ifndef SENSORES_H
#define SENSORES_H

class sensor {
  public:
    void init(void);
    void getmuestra(void);
    String temperatura;
    String humedad;
};

void sensor::init(void) {}

void sensor::getmuestra(void) {
  temperatura = "0";
  humedad = "0";
}

#endif