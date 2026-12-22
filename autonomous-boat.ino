// placeholder variables
#include <ESP32Servo.h>



// servo
const int servoPin = 21;
const int openDoorDegrees = 90;
const int closeDoorDegrees = 180;


// to avoid false distance readings of a pulse of the wrong sensor

void setup() {


  setupSensors();
  doorServo.attach(servoPin);  // attaches the servo on pin to the servo object
  setupEngines();
  setupRemote();

  Serial.begin(9600);  // Start serial monitor
}

void loop() {
  // tests
  printDistancesFromSensors();
  rotateServo(openDoorDegrees);
  rotateServo(closeDoorDegrees);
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
