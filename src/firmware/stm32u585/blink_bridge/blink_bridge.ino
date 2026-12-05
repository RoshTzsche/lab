// blink_bridge.ino — primera prueba del Bridge (MCU STM32U585)
//
// El MCU *ofrece* (provide) la función "set_led". Linux la invoca por RPC:
//   python3 -m labbio.bridge set_led true
//
// Compilar y grabar (en el UNO Q):
//   arduino-cli compile --fqbn arduino:zephyr:unoq --upload src/firmware/stm32u585/blink_bridge

#include "Arduino_RouterBridge.h"

void set_led(bool on) {
  // El LED integrado es activo en bajo: LOW = encendido.
  digitalWrite(LED_BUILTIN, on ? LOW : HIGH);
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);   // empieza apagado
  Bridge.begin();
  Bridge.provide("set_led", set_led); // agrega "set_led" a la tabla del router
}

void loop() {}
