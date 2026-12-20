// placeholder variables
#include <ESP32Servo.h>

// sensors
const int forwardTrigPin = 15;
const int forwardEchoPin = 35;
const int leftTrigPin = 4;
const int leftEchoPin = 34;
const int rightTrigPin = 27;
const int rightEchoPin = 33;

// servo
const int servoPin = 21;
const int openDoorDegrees = 90;
const int closeDoorDegrees = 180;

Servo doorServo;
// to avoid false distance readings of a pulse of the wrong sensor
const int timeoutBetweenPulses = 30000;

void setup() {

  pinMode(forwardTrigPin, OUTPUT);  // Trigger sends the pulse
  pinMode(forwardEchoPin, INPUT);   // Echo receives the reflection
  pinMode(leftTrigPin, OUTPUT);     // Trigger sends the pulse
  pinMode(leftEchoPin, INPUT);      // Echo receives the reflection
  pinMode(rightTrigPin, OUTPUT);    // Trigger sends the pulse
  pinMode(rightEchoPin, INPUT);     // Echo receives the reflection

  doorServo.attach(servoPin);  // attaches the servo on pin to the servo object
  Serial.begin(9600);          // Start serial monitor
}

void loop() {
  printDistancesFromSensors();
  rotateServo(openDoorDegrees);
  rotateServo(closeDoorDegrees);

  delay(3000);
}


void rotateServo(int degrees) {
  doorServo.write(degrees);
  const int degreesRotated = doorServo.read();
  Serial.printf("Servo rotated %d degrees \n", degreesRotated);
}
void printDistancesFromSensors() {
  int distanceFromFront = CalculateDistanceFroSensor(forwardTrigPin, forwardEchoPin);
  int distanceFromLeft = CalculateDistanceFroSensor(leftTrigPin, leftEchoPin);
  int distanceFromRight = CalculateDistanceFroSensor(rightTrigPin, rightEchoPin);
  Serial.printf("Distance From Front: %d cm , distance from left: %d cm , Distance From Right: %d cm \n", distanceFromFront, distanceFromLeft, distanceFromRight);
}
// in cm
int CalculateDistanceFroSensor(int triggerPin, int EchoPin) {
  // Make sure trigger is clear
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);

  // Send a 10 µs HIGH pulse
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);

  // Time how long the echo stays HIGH (microseconds)
  int duration = pulseIn(EchoPin, HIGH, timeoutBetweenPulses);

  // Convert to centimeters (sound ~0.034 cm/µs, halved for round trip)
  return duration * 0.034 / 2;
}