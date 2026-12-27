

#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

void setupBluetooth() {
  SerialBT.begin("ESP32test");
}

void printToBluetooth(const char* format, ...) {
  char buffer[256];

  va_list args;
  va_start(args, format);
  vsnprintf(buffer, sizeof(buffer), format, args);
  va_end(args);

  if (SerialBT.hasClient()) {
    SerialBT.print(buffer);
  }
  printf("%s",buffer);
}