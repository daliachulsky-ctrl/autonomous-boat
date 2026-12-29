// placeholder variables
#include <ESP32Servo.h>
#include "BluetoothSerial.h"

void setupBluetooth();
void onRemoteSwitchChange();

enum Direction {
  DIR_NONE,
  DIR_FORWARD,
  DIR_RIGHT,
  DIR_LEFT
};
enum Orientation {
  ORIENT_FORWARD,
  ORIENT_LEFT,
  ORIENT_RIGHT
};

//servo
Servo doorServo;
const int servoPin = 21;



volatile bool remoteOverrideActiveFlag = false;

const String OPEN = "open";
const String CLOSE = "close";

BluetoothSerial SerialBT;


void setup() {


  setupSensors();
  doorServo.attach(servoPin);  // attaches the servo on pin to the servo object
  setupEngines();
  initializeMap();
  setupBluetooth();
  Serial.begin(115200);  // Start serial monitor
}

// TODO: change write to writeMicroseconds and use values between 1000 (neutral) and 2000-2500
void loop() {
  // autonomous
  if (SerialBT.available()) {
    String command = SerialBT.readStringUntil('\n');
    command.trim();
    if (command != "") {
      printToBluetooth("received command %s from bluetooth, moving to override mode \n", command);
      remoteOverrideActiveFlag = true;
      if (command == OPEN || command == CLOSE) {
        printToBluetooth("servo command \n");
        operateServo(command);
      } else {
        // doesn't get to this branch for some reason
        printToBluetooth("dc engine command \n");
        operateDcEngines(command);
      }
    }
  }
  if (!remoteOverrideActiveFlag) {
    moveAutonomously();
  }
}

void testEngine() {
  // MoveForward(150);
  // delay(200);
  // Stop();
  // MoveBackward(150);
  // delay(200);
  // Stop();
  // MoveLeft(150);
  // delay(200);
  // Stop();
  // MoveRight(150);
  // delay(200);
  // Stop();
}
void rotateServo(int degrees) {
  int microseconds = degrees == 0 ? 800 : 1800;
  doorServo.writeMicroseconds(degrees);
  const int degreesRotated = doorServo.read();
  printToBluetooth("Servo rotated %d degrees \n", degreesRotated);
}
void printDistancesFromSensors() {
  int distanceFromFront = getFrontDistance();
  int distanceFromLeft = getLeftDistance();
  int distanceFromRight = getRightDistance();
  printToBluetooth("Distance From Front: %d cm , distance from left: %d cm , Distance From Right: %d cm \n", distanceFromFront, distanceFromLeft, distanceFromRight);
}
