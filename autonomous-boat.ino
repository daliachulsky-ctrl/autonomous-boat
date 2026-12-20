// placeholder variables
const int forwardTrigPin = 9;
const int forwardEchoPin = 10;
const int leftTrigPin = 11;
const int leftEchoPin = 12;
const int rightTrigPin = 13;
const int rightEchoPin = 14;

void setup() {
  pinMode(forwardTrigPin, OUTPUT);  // Trigger sends the pulse
  pinMode(forwardEchoPin, INPUT);   // Echo receives the reflection
  pinMode(leftTrigPin, OUTPUT);     // Trigger sends the pulse
  pinMode(leftEchoPin, INPUT);      // Echo receives the reflection
  pinMode(rightTrigPin, OUTPUT);    // Trigger sends the pulse
  pinMode(rightEchoPin, INPUT);     // Echo receives the reflection
  Serial.begin(9600);               // Start serial monitor
}

void loop() {
  int distanceFromFront = CalculateDistanceFroSensor(forwardTrigPin, forwardEchoPin);
  int distanceFromLeft = CalculateDistanceFroSensor(leftTrigPin, leftEchoPin);
  int distanceFromRight = CalculateDistanceFroSensor(rightTrigPin, rightEchoPin);
  Serial.printf("Distance From Front: %d cm , distance from left: %d cm , Distance From Right: %d", distanceFromFront, distanceFromLeft, distanceFromRight);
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
  int duration = pulseIn(EchoPin, HIGH);

  // Convert to centimeters (sound ~0.034 cm/µs, halved for round trip)
  return duration * 0.034 / 2;
}