#include <Arduino.h>
#include <stdlib.h>
#include <string.h>
#include "Arduino_RouterBridge.h"
#include "display_st7735.h"

constexpr size_t RX_BUF_SIZE = 48;
char rxPayload[RX_BUF_SIZE] = {0};
volatile bool uiDirty = false;

// Callback RPC (cero operaciones SPI aqui)
void onTelemetry(String payload) {
  payload.toCharArray(rxPayload, RX_BUF_SIZE);
  uiDirty = true;
}

// Separa campos delimitados por '|' sin usar strtok (thread-safe y sin dependencia de libc)
char* nextField(char*& cursor) {
  if (!cursor || *cursor == '\0') {
    return nullptr;
  }
  char* start = cursor;
  while (*cursor != '\0' && *cursor != '|') {
    ++cursor;
  }
  if (*cursor == '|') {
    *cursor = '\0';
    ++cursor;
  }
  return start;
}

void processAndRender(const char* raw) {
  char buf[RX_BUF_SIZE];
  strncpy(buf, raw, RX_BUF_SIZE - 1);
  buf[RX_BUF_SIZE - 1] = '\0';

  char* cursor  = buf;
  char* tokNet  = nextField(cursor);
  char* tokIp   = nextField(cursor);
  char* tokCpu  = nextField(cursor);
  char* tokRam  = nextField(cursor);
  char* tokTemp = nextField(cursor);

  if (!tokNet || !tokIp || !tokCpu || !tokRam || !tokTemp) {
    return;
  }

  bool netOnline = (atoi(tokNet) != 0);
  int cpuPct     = atoi(tokCpu);
  int ramPct     = atoi(tokRam);
  int tempC      = atoi(tokTemp);

  tftUpdateDashboard(netOnline, tokIp, cpuPct, ramPct, tempC);
}

void setup() {
  tftInit();
  tftDrawDashboardStatic();
  tftUpdateDashboard(false, "WAIT BRIDGE...", 0, 0, 0);

  Bridge.begin();
  Bridge.provide("set_telemetry", onTelemetry);
}

void loop() {
  if (uiDirty) {
    char localCopy[RX_BUF_SIZE];
    strncpy(localCopy, rxPayload, RX_BUF_SIZE - 1);
    localCopy[RX_BUF_SIZE - 1] = '\0';
    uiDirty = false;

    processAndRender(localCopy);
  }
  delay(20);
}

