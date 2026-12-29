using namespace std;

#include "BluetoothSerial.h"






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
  printf("%s", buffer);
}

bool operateDcEngines(String command) {
  if (SerialBT.available()) {
    int duty = 150;
    printToBluetooth("raw=[%s] len=%d\n", command.c_str(), command.length());
    if (command == "forward") {
      MoveForward(duty);
      delay(200);
      return true;
    }
    if (command == "backward") {
      MoveBackward(duty);
      delay(200);
      return true;
    }
    if (command == "left") {
      MoveLeft(duty);
      delay(200);
      return true;
    }
    if (command == "right") {
      MoveRight(duty);
      delay(200);
      return true;
    }
  }
  return false;
}

bool operateServo(String command) {
  if (SerialBT.available()) {
    printToBluetooth("raw=[%s] len=%d\n", command.c_str(), command.length());
    int degreeValue = command == OPEN ? 1800 : 800;
    printToBluetooth("received degree %d \n", degreeValue);
    if (degreeValue != 0) {
      doorServo.writeMicroseconds(degreeValue);
      int degreesRotated = doorServo.read();
      printToBluetooth("Servo rotated %d degrees \n", degreesRotated);
      delay(200);
    }
    return true;
  }
  return false;
}

void ARDUINO_ISR_ATTR onRemoteSwitchChange() {
  remoteOverrideActiveFlag = false;
  if (SerialBT.available()) {
    String command = SerialBT.readStringUntil('\n');
    remoteOverrideActiveFlag = command != "" ? true : false;
  }
}