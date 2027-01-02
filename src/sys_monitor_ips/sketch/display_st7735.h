#pragma once

#include <Arduino.h>
#include <stdint.h>

// Pines SPI2 y control en encabezado 3.3V del STM32U585
// SCK -> D13, MOSI -> D11 (gestionados por SPI.h)
constexpr uint8_t TFT_PIN_CS  = 10;
constexpr uint8_t TFT_PIN_DC  = 9;
constexpr uint8_t TFT_PIN_RES = 8;

// Resolucion en modo horizontal (landscape)
constexpr uint16_t TFT_W = 160;
constexpr uint16_t TFT_H = 80;

// Offsets de GRAM en landscape para IPS 0.96" 80x160.
// Varian segun el fabricante del PCB: si ves bordes corridos, prueba (0, 24).
constexpr uint16_t TFT_X_OFFSET = 1;
constexpr uint16_t TFT_Y_OFFSET = 26;

// Paleta RGB565
constexpr uint16_t COL_BG       = 0x0000; // Negro puro
constexpr uint16_t COL_HDR_BG   = 0x10A2; // Gris azulado oscuro
constexpr uint16_t COL_BAR_BG   = 0x2104; // Fondo de barra vacia
constexpr uint16_t COL_FRAME    = 0x6B4D; // Borde gris suave
constexpr uint16_t COL_TEXT     = 0xFFFF; // Blanco
constexpr uint16_t COL_MUTED    = 0x9CD3; // Gris claro
constexpr uint16_t COL_CYAN     = 0x07FF; // Acento / CPU normal
constexpr uint16_t COL_GREEN    = 0x07E0; // Online / RAM normal
constexpr uint16_t COL_YELLOW   = 0xFFE0; // Carga media
constexpr uint16_t COL_RED      = 0xF800; // Offline / Carga o temp alta

void tftInit();
void tftFillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void tftDrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void tftDrawChar(uint16_t x, uint16_t y, char c, uint16_t fg, uint16_t bg);
void tftDrawText(uint16_t x, uint16_t y, const char* str, uint16_t fg, uint16_t bg);

// Dibuja el esqueleto fijo de la UI una sola vez al arrancar
void tftDrawDashboardStatic();

// Actualiza unicamente las zonas dinamicas (sin borrar toda la pantalla -> cero parpadeo)
void tftUpdateDashboard(bool netOnline, const char* ip, int cpuPct, int ramPct, int tempC);
