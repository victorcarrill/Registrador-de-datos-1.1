#ifndef MICROSD_H
#define MICROSD_H
#include <SD.h>
#include <SPI.h>

#define MICROSD_CS 26
#define MICROSD_MISO 35
#define MICROSD_MOSI 14
#define MICROSD_SCK  27

File MicroSD_File;
SPIClass spiSD(VSPI);

class MicroSD  {
  public:
    uint8_t contador = 0;
    String filename;
    void MicroSD_init(void);
    void SaveFile(String msg);
    void ReadFile(void);
    void updateFilename(String fecha);
};

void MicroSD::MicroSD_init(void) {
  spiSD.begin(MICROSD_SCK, MICROSD_MISO, MICROSD_MOSI, MICROSD_CS);
  if (!SD.begin(MICROSD_CS, spiSD)) {
    Serial.println(F("Falló la inicialización del módulo MicroSD"));
  } else {
    Serial.println(F("MicroSD inicializada con éxito"));
  }
}

void MicroSD::updateFilename(String fecha) {
  int d = fecha.substring(0,2).toInt();
  int m = fecha.substring(3,5).toInt();
  int y = fecha.substring(6).toInt();

  char buffer[20];
  sprintf(buffer, "/%04d_%02d_%02d.json", y, m, d);
  filename = String(buffer);
}

void MicroSD::SaveFile(String msg) {
  MicroSD_File = SD.open(filename, FILE_APPEND);
  if (MicroSD_File) {
    MicroSD_File.println(msg);
    MicroSD_File.close();
  } else {
    Serial.print(F("Error abriendo archivo: "));
    Serial.println(filename);
  }
}

void MicroSD::ReadFile(void) {
  MicroSD_File = SD.open(filename);
  if (MicroSD_File) {
    Serial.println("Archivo:");
    while (MicroSD_File.available()) {
      Serial.write(MicroSD_File.read());
    }
    MicroSD_File.close();
  } else {
    Serial.println("Error abriendo archivo");
  }
}

#endif