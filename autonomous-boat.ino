// placeholder variables
#include <ESP32Servo.h>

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
// remote control
const int servoChannel = 2;
const int rightDcEngineChannel = 4;
const int leftDcEngineChannel = 3;
const int overrideSwitchChannel = 5;

//servo
Servo doorServo;
const int servoPin = 21;
const int openDoorDegrees = 90;
const int closeDoorDegrees = 180;


volatile bool remoteOverrideActiveFlag = false;



void setup() {


  setupSensors();
  doorServo.attach(servoPin);  // attaches the servo on pin to the servo object
  setupEngines();
  setupRemote();
  initializeMap();
  setupBluetooth();
  //interrupt and move to remote mode
  attachInterrupt(overrideSwitchChannel, onRemoteSwitchChange, RISING);
  Serial.begin(115200);  // Start serial monitor
}

void loop() {
  // autonomous
  MoveForward(150);
  delay(200);
  Stop();
   MoveBackward(150);
  delay(200);
  Stop();
   MoveLeft(150);
  delay(200);
  Stop();
   MoveRight(150);
  delay(200);
  Stop();
  // if (!remoteOverrideActiveFlag) {
  //   moveAutonomously();
  // }
  Stop();
  // handle remote
}
void rotateServo(int degrees) {
  doorServo.write(degrees);
  const int degreesRotated = doorServo.read();
  printToBluetooth("Servo rotated %d degrees \n", degreesRotated);
}
void printDistancesFromSensors() {
  int distanceFromFront = getFrontDistance();
  int distanceFromLeft = getLeftDistance();
  int distanceFromRight = getRightDistance();
  printToBluetooth("Distance From Front: %d cm , distance from left: %d cm , Distance From Right: %d cm \n", distanceFromFront, distanceFromLeft, distanceFromRight);
}
