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


// to avoid false distance readings of a pulse of the wrong sensor

void setup() {


  setupSensors();
  doorServo.attach(servoPin);  // attaches the servo on pin to the servo object
  setupEngines();
  setupRemote();
  initializeMap();
  //interrupt and move to remote mode
  attachInterrupt(overrideSwitchChannel, onRemoteSwitchChange, RISING);
  Serial.begin(9600);  // Start serial monitor
}

void loop() {
  // autonomous
  Serial.print("testing dc engines");
  MoveBackward(150);
  delay(200);
  Stop();
  delay(200);

  MoveForward(150);
  delay(200);
  Stop();
  delay(200);

  MoveLeft(150);
  delay(200);
  Stop();
  delay(200);

  MoveRight(150);
  delay(200);
  Stop();
  delay(200);

  if (!remoteOverrideActiveFlag) {
    moveAutonomously();
  }
  Stop()
  // handle remote
}
void rotateServo(int degrees) {
  doorServo.write(degrees);
  const int degreesRotated = doorServo.read();
  Serial.printf("Servo rotated %d degrees \n", degreesRotated);
}
void printDistancesFromSensors() {
  int distanceFromFront = getFrontDistance();
  int distanceFromLeft = getLeftDistance();
  int distanceFromRight = getRightDistance();
  Serial.printf("Distance From Front: %d cm , distance from left: %d cm , Distance From Right: %d cm \n", distanceFromFront, distanceFromLeft, distanceFromRight);
}
