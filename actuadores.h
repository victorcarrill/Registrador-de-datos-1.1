#ifndef actuadores_H
#define actuadores_H 
#include <Wire.h>
#include <LiquidCrystal_I2C.h> 

#define SDA_PIN 21
#define SCL_PIN 22
#define I2C_ADDR    0x27
#define LCD_COLUMNS 16
#define LCD_LINES   2

LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

class actuador {
  public:
    void lcd_init(void);
    void lcd_imprimir(String fila1, String fila2);
};

void actuador::lcd_init(void) {
  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
  Serial.println(F("Pantalla inicializada"));
}

void actuador::lcd_imprimir(String fila1, String fila2) {
  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 0);
  lcd.print(fila1);

  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(fila2);
}

#endif