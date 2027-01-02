#include "display_st7735.h"
#include <SPI.h>
#include <stdio.h>

namespace {

// 4 MHz es estable en protoboard con cables Dupont; SPI Modo 0, MSB primero
const SPISettings kSpiCfg(4000000, MSBFIRST, SPI_MODE0);

// Fuente bitmap 5x7 (ASCII 32..95, formato columna-mayor: bit 0 = fila superior)
// El caracter '^' (ASCII 94) se reemplaza por el simbolo de grado (°) para temperatura.
const uint8_t kFont5x7[64][5] = {
  {0x00, 0x00, 0x00, 0x00, 0x00}, // ' ' (32)
  {0x00, 0x00, 0x5F, 0x00, 0x00}, // '!' (33)
  {0x00, 0x07, 0x00, 0x07, 0x00}, // '"' (34)
  {0x14, 0x7F, 0x14, 0x7F, 0x14}, // '#' (35)
  {0x24, 0x2A, 0x7F, 0x2A, 0x12}, // '$' (36)
  {0x23, 0x13, 0x08, 0x64, 0x62}, // '%' (37)
  {0x36, 0x49, 0x55, 0x22, 0x50}, // '&' (38)
  {0x00, 0x05, 0x03, 0x00, 0x00}, // ''' (39)
  {0x00, 0x1C, 0x22, 0x41, 0x00}, // '(' (40)
  {0x00, 0x41, 0x22, 0x1C, 0x00}, // ')' (41)
  {0x14, 0x08, 0x3E, 0x08, 0x14}, // '*' (42)
  {0x08, 0x08, 0x3E, 0x08, 0x08}, // '+' (43)
  {0x00, 0x50, 0x30, 0x00, 0x00}, // ',' (44)
  {0x08, 0x08, 0x08, 0x08, 0x08}, // '-' (45)
  {0x00, 0x60, 0x60, 0x00, 0x00}, // '.' (46)
  {0x20, 0x10, 0x08, 0x04, 0x02}, // '/' (47)
  {0x3E, 0x51, 0x49, 0x45, 0x3E}, // '0' (48)
  {0x00, 0x42, 0x7F, 0x40, 0x00}, // '1' (49)
  {0x42, 0x61, 0x51, 0x49, 0x46}, // '2' (50)
  {0x21, 0x41, 0x45, 0x4B, 0x31}, // '3' (51)
  {0x18, 0x14, 0x12, 0x7F, 0x10}, // '4' (52)
  {0x27, 0x45, 0x45, 0x45, 0x39}, // '5' (53)
  {0x3C, 0x4A, 0x49, 0x49, 0x30}, // '6' (54)
  {0x01, 0x71, 0x09, 0x05, 0x03}, // '7' (55)
  {0x36, 0x49, 0x49, 0x49, 0x36}, // '8' (56)
  {0x06, 0x49, 0x49, 0x29, 0x1E}, // '9' (57)
  {0x00, 0x36, 0x36, 0x00, 0x00}, // ':' (58)
  {0x00, 0x56, 0x36, 0x00, 0x00}, // ';' (59)
  {0x08, 0x14, 0x22, 0x41, 0x00}, // '<' (60)
  {0x14, 0x14, 0x14, 0x14, 0x14}, // '=' (61)
  {0x00, 0x41, 0x22, 0x14, 0x08}, // '>' (62)
  {0x02, 0x01, 0x51, 0x09, 0x06}, // '?' (63)
  {0x32, 0x49, 0x79, 0x41, 0x3E}, // '@' (64)
  {0x7E, 0x11, 0x11, 0x11, 0x7E}, // 'A' (65)
  {0x7F, 0x49, 0x49, 0x49, 0x36}, // 'B' (66)
  {0x3E, 0x41, 0x41, 0x41, 0x22}, // 'C' (67)
  {0x7F, 0x41, 0x41, 0x22, 0x1C}, // 'D' (68)
  {0x7F, 0x49, 0x49, 0x49, 0x41}, // 'E' (69)
  {0x7F, 0x09, 0x09, 0x09, 0x01}, // 'F' (70)
  {0x3E, 0x41, 0x49, 0x49, 0x7A}, // 'G' (71)
  {0x7F, 0x08, 0x08, 0x08, 0x7F}, // 'H' (72)
  {0x00, 0x41, 0x7F, 0x41, 0x00}, // 'I' (73)
  {0x20, 0x40, 0x41, 0x3F, 0x01}, // 'J' (74)
  {0x7F, 0x08, 0x14, 0x22, 0x41}, // 'K' (75)
  {0x7F, 0x40, 0x40, 0x40, 0x40}, // 'L' (76)
  {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // 'M' (77)
  {0x7F, 0x04, 0x08, 0x10, 0x7F}, // 'N' (78)
  {0x3E, 0x41, 0x41, 0x41, 0x3E}, // 'O' (79)
  {0x7F, 0x09, 0x09, 0x09, 0x06}, // 'P' (80)
  {0x3E, 0x41, 0x51, 0x21, 0x5E}, // 'Q' (81)
  {0x7F, 0x09, 0x19, 0x29, 0x46}, // 'R' (82)
  {0x46, 0x49, 0x49, 0x49, 0x31}, // 'S' (83)
  {0x01, 0x01, 0x7F, 0x01, 0x01}, // 'T' (84)
  {0x3F, 0x40, 0x40, 0x40, 0x3F}, // 'U' (85)
  {0x1F, 0x20, 0x40, 0x20, 0x1F}, // 'V' (86)
  {0x3F, 0x40, 0x38, 0x40, 0x3F}, // 'W' (87)
  {0x63, 0x14, 0x08, 0x14, 0x63}, // 'X' (88)
  {0x07, 0x08, 0x70, 0x08, 0x07}, // 'Y' (89)
  {0x61, 0x51, 0x49, 0x45, 0x43}, // 'Z' (90)
  {0x00, 0x7F, 0x41, 0x41, 0x00}, // '[' (91)
  {0x02, 0x04, 0x08, 0x10, 0x20}, // '\' (92)
  {0x00, 0x41, 0x41, 0x7F, 0x00}, // ']' (93)
  {0x00, 0x02, 0x05, 0x02, 0x00}, // '^' -> glifo personalizado de grado (°) (94)
  {0x40, 0x40, 0x40, 0x40, 0x40}  // '_' (95)
};

inline void sendCmd(uint8_t cmd) {
  digitalWrite(TFT_PIN_DC, LOW);
  digitalWrite(TFT_PIN_CS, LOW);
  SPI.transfer(cmd);
  digitalWrite(TFT_PIN_CS, HIGH);
}

inline void sendData(uint8_t data) {
  digitalWrite(TFT_PIN_DC, HIGH);
  digitalWrite(TFT_PIN_CS, LOW);
  SPI.transfer(data);
  digitalWrite(TFT_PIN_CS, HIGH);
}

void setWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
  x0 += TFT_X_OFFSET;
  x1 += TFT_X_OFFSET;
  y0 += TFT_Y_OFFSET;
  y1 += TFT_Y_OFFSET;

  sendCmd(0x2A); // CASET
  sendData(x0 >> 8); sendData(x0 & 0xFF);
  sendData(x1 >> 8); sendData(x1 & 0xFF);

  sendCmd(0x2B); // RASET
  sendData(y0 >> 8); sendData(y0 & 0xFF);
  sendData(y1 >> 8); sendData(y1 & 0xFF);

  sendCmd(0x2C); // RAMWR
}

int clampInt(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

uint16_t colorForLoad(int pct, uint16_t baseColor) {
  if (pct >= 85) return COL_RED;
  if (pct >= 65) return COL_YELLOW;
  return baseColor;
}

uint16_t colorForTemp(int tempC) {
  if (tempC >= 75) return COL_RED;
  if (tempC >= 55) return COL_YELLOW;
  return COL_CYAN;
}

void drawProgressBar(uint16_t x, uint16_t y, uint16_t innerW, uint16_t innerH, int pct, uint16_t fg) {
  pct = clampInt(pct, 0, 100);
  uint16_t fillW = static_cast<uint16_t>((pct * static_cast<int>(innerW)) / 100);
  if (fillW > 0) {
    tftFillRect(x, y, fillW, innerH, fg);
  }
  if (fillW < innerW) {
    tftFillRect(x + fillW, y, innerW - fillW, innerH, COL_BAR_BG);
  }
}

} // namespace

void tftInit() {
  pinMode(TFT_PIN_CS, OUTPUT);
  pinMode(TFT_PIN_DC, OUTPUT);
  pinMode(TFT_PIN_RES, OUTPUT);
  digitalWrite(TFT_PIN_CS, HIGH);

  // Reset hardware
  digitalWrite(TFT_PIN_RES, LOW);
  delay(20);
  digitalWrite(TFT_PIN_RES, HIGH);
  delay(120);

  SPI.begin();

  SPI.beginTransaction(kSpiCfg);
  sendCmd(0x01); // SWRESET
  SPI.endTransaction();
  delay(150);

  SPI.beginTransaction(kSpiCfg);
  sendCmd(0x11); // SLPOUT
  SPI.endTransaction();
  delay(120);

  SPI.beginTransaction(kSpiCfg);
  sendCmd(0x3A); sendData(0x05); // COLMOD: RGB565 (16 bits/pixel)

  // MADCTL: 0x68 = Landscape (MV=1, MX=1) + orden BGR.
  // Si queda de cabeza usa 0xA8; si rojo y azul salen invertidos quita 0x08 (usa 0x60 o 0xA0).
  sendCmd(0x36); sendData(0x68);

  sendCmd(0x21); // INVON: necesario en la mayoria de paneles IPS 0.96"
  sendCmd(0x29); // DISPON
  SPI.endTransaction();
  delay(20);

  tftFillRect(0, 0, TFT_W, TFT_H, COL_BG);
}

void tftFillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
  if (w == 0 || h == 0 || x >= TFT_W || y >= TFT_H) return;
  if (x + w > TFT_W) w = TFT_W - x;
  if (y + h > TFT_H) h = TFT_H - y;

  uint8_t hi = color >> 8;
  uint8_t lo = color & 0xFF;
  uint32_t total = static_cast<uint32_t>(w) * h;

  SPI.beginTransaction(kSpiCfg);
  setWindow(x, y, x + w - 1, y + h - 1);
  digitalWrite(TFT_PIN_DC, HIGH);
  digitalWrite(TFT_PIN_CS, LOW);
  for (uint32_t i = 0; i < total; ++i) {
    SPI.transfer(hi);
    SPI.transfer(lo);
  }
  digitalWrite(TFT_PIN_CS, HIGH);
  SPI.endTransaction();
}

void tftDrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
  if (w < 2 || h < 2) return;
  tftFillRect(x, y, w, 1, color);
  tftFillRect(x, y + h - 1, w, 1, color);
  tftFillRect(x, y, 1, h, color);
  tftFillRect(x + w - 1, y, 1, h, color);
}

void tftDrawChar(uint16_t x, uint16_t y, char c, uint16_t fg, uint16_t bg) {
  if (x + 6 > TFT_W || y + 7 > TFT_H) return;

  // Convertir minusculas a mayusculas para mantener la tabla compacta
  if (c >= 'a' && c <= 'z') c = static_cast<char>(c - ('a' - 'A'));
  if (c < 32 || c > 95) c = '?';

  const uint8_t* glyph = kFont5x7[c - 32];
  uint8_t fgHi = fg >> 8, fgLo = fg & 0xFF;
  uint8_t bgHi = bg >> 8, bgLo = bg & 0xFF;

  SPI.beginTransaction(kSpiCfg);
  setWindow(x, y, x + 5, y + 6); // Celda de 6x7 (incluye 1 px de separacion derecha)
  digitalWrite(TFT_PIN_DC, HIGH);
  digitalWrite(TFT_PIN_CS, LOW);

  for (uint8_t row = 0; row < 7; ++row) {
    uint8_t mask = static_cast<uint8_t>(1U << row);
    for (uint8_t col = 0; col < 5; ++col) {
      if (glyph[col] & mask) {
        SPI.transfer(fgHi);
        SPI.transfer(fgLo);
      } else {
        SPI.transfer(bgHi);
        SPI.transfer(bgLo);
      }
    }
    // Columna de espacio entre caracteres
    SPI.transfer(bgHi);
    SPI.transfer(bgLo);
  }

  digitalWrite(TFT_PIN_CS, HIGH);
  SPI.endTransaction();
}

void tftDrawText(uint16_t x, uint16_t y, const char* str, uint16_t fg, uint16_t bg) {
  while (*str && (x + 6 <= TFT_W)) {
    tftDrawChar(x, y, *str++, fg, bg);
    x += 6;
  }
}

void tftDrawDashboardStatic() {
  tftFillRect(0, 0, TFT_W, TFT_H, COL_BG);

  // Barra superior (estado de red + IP) y linea de acento
  tftFillRect(0, 0, TFT_W, 19, COL_HDR_BG);
  tftFillRect(38, 4, 1, 11, COL_FRAME);
  tftFillRect(0, 19, TFT_W, 1, COL_CYAN);

  // Etiquetas y marcos de las 3 barras de telemetria (80 px utiles de ancho)
  tftDrawText(6, 26, "CPU", COL_MUTED, COL_BG);
  tftDrawRect(30, 25, 84, 9, COL_FRAME);

  tftDrawText(6, 46, "RAM", COL_MUTED, COL_BG);
  tftDrawRect(30, 45, 84, 9, COL_FRAME);

  tftDrawText(6, 66, "TMP", COL_MUTED, COL_BG);
  tftDrawRect(30, 65, 84, 9, COL_FRAME);
}

void tftUpdateDashboard(bool netOnline, const char* ip, int cpuPct, int ramPct, int tempC) {
  // 1. Indicador LED + texto de estado de red
  uint16_t netColor = netOnline ? COL_GREEN : COL_RED;
  tftFillRect(5, 6, 6, 7, netColor);
  tftDrawText(15, 6, netOnline ? "NET" : "OFF", netColor, COL_HDR_BG);

  // 2. Direccion IP fija a 15 caracteres (rellena con espacios para limpiar digitos previos)
  char ipBuf[16];
  snprintf(ipBuf, sizeof(ipBuf), "%-15.15s", ip ? ip : "OFFLINE");
  tftDrawText(44, 6, ipBuf, COL_TEXT, COL_HDR_BG);

  // 3. Fila CPU
  uint16_t cpuCol = colorForLoad(cpuPct, COL_CYAN);
  drawProgressBar(32, 27, 80, 5, cpuPct, cpuCol);
  char valBuf[8];
  snprintf(valBuf, sizeof(valBuf), "%3d%%", clampInt(cpuPct, 0, 100));
  tftDrawText(122, 26, valBuf, COL_TEXT, COL_BG);

  // 4. Fila RAM
  uint16_t ramCol = colorForLoad(ramPct, COL_GREEN);
  drawProgressBar(32, 47, 80, 5, ramPct, ramCol);
  snprintf(valBuf, sizeof(valBuf), "%3d%%", clampInt(ramPct, 0, 100));
  tftDrawText(122, 46, valBuf, COL_TEXT, COL_BG);

  // 5. Fila Temperatura (barra mapeada de 20°C a 90°C)
  int tempPct = ((clampInt(tempC, 20, 90) - 20) * 100) / 70;
  uint16_t tmpCol = colorForTemp(tempC);
  drawProgressBar(32, 67, 80, 5, tempPct, tmpCol);
  snprintf(valBuf, sizeof(valBuf), "%3d^C", clampInt(tempC, 0, 120));
  tftDrawText(122, 66, valBuf, tmpCol, COL_BG);
}
