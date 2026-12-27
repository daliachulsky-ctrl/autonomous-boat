

#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

void setupBluetooth() {
  SerialBT.begin("ESP32test");
}

void printToBluetooth(const char* msg) {
  if (SerialBT.hasClient()) {
    SerialBT.print(msg);
  }
  printf("%s", msg);
}