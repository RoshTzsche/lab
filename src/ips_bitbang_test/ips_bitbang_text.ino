#include <Arduino.h>

constexpr uint8_t PIN_RES = 8;
constexpr uint8_t PIN_DC  = 9;
constexpr uint8_t PIN_CS  = 10;
constexpr uint8_t PIN_SDA = 11;
constexpr uint8_t PIN_SCL = 13;

void sendByte(uint8_t b) {
  for (uint8_t mask = 0x80; mask != 0; mask >>= 1) {
    digitalWrite(PIN_SDA, (b & mask) ? HIGH : LOW);
    digitalWrite(PIN_SCL, HIGH);
    digitalWrite(PIN_SCL, LOW);
  }
}

void cmd0(uint8_t c) {
  digitalWrite(PIN_CS, LOW);
  digitalWrite(PIN_DC, LOW);
  sendByte(c);
  digitalWrite(PIN_CS, HIGH);
}

void cmd1(uint8_t c, uint8_t d0) {
  digitalWrite(PIN_CS, LOW);
  digitalWrite(PIN_DC, LOW);
  sendByte(c);
  digitalWrite(PIN_DC, HIGH);
  sendByte(d0);
  digitalWrite(PIN_CS, HIGH);
}

void cmd4(uint8_t c, uint8_t d0, uint8_t d1, uint8_t d2, uint8_t d3) {
  digitalWrite(PIN_CS, LOW);
  digitalWrite(PIN_DC, LOW);
  sendByte(c);
  digitalWrite(PIN_DC, HIGH);
  sendByte(d0);
  sendByte(d1);
  sendByte(d2);
  sendByte(d3);
  digitalWrite(PIN_CS, HIGH);
}

void fillAll(uint16_t color) {
  // Barre toda la GRAM (132x162) para descartar errores de offset
  cmd4(0x2A, 0x00, 0x00, 0x00, 131);
  cmd4(0x2B, 0x00, 0x00, 0x00, 161);

  uint8_t hi = color >> 8;
  uint8_t lo = color & 0xFF;

  digitalWrite(PIN_CS, LOW);
  digitalWrite(PIN_DC, LOW);
  sendByte(0x2C); // RAMWR
  digitalWrite(PIN_DC, HIGH);
  for (uint32_t i = 0; i < 132UL * 162UL; ++i) {
    sendByte(hi);
    sendByte(lo);
  }
  digitalWrite(PIN_CS, HIGH);
}

void setup() {
  pinMode(PIN_RES, OUTPUT);
  pinMode(PIN_DC, OUTPUT);
  pinMode(PIN_CS, OUTPUT);
  pinMode(PIN_SDA, OUTPUT);
  pinMode(PIN_SCL, OUTPUT);

  digitalWrite(PIN_CS, HIGH);
  digitalWrite(PIN_DC, HIGH);
  digitalWrite(PIN_SCL, LOW); // Modo 0: reloj inactivo en LOW

  // Reset por hardware
  digitalWrite(PIN_RES, HIGH);
  delay(20);
  digitalWrite(PIN_RES, LOW);
  delay(50);
  digitalWrite(PIN_RES, HIGH);
  delay(150);

  cmd0(0x01); delay(150); // SWRESET
  cmd0(0x11); delay(150); // SLPOUT
  cmd1(0x3A, 0x05);       // COLMOD: RGB565
  cmd1(0x36, 0x08);       // MADCTL
  cmd0(0x21);             // INVON
  cmd0(0x13); delay(20);  // NORON
  cmd0(0x29); delay(100); // DISPON
}

void loop() {
  fillAll(0xF800); delay(1000); // Rojo
  fillAll(0x07E0); delay(1000); // Verde
  fillAll(0x001F); delay(1000); // Azul
}
