
// sensors
const int forwardTrigPin = 22;
const int forwardEchoPin = 27;
const int leftTrigPin = 2;
const int leftEchoPin = 23;
const int rightTrigPin = 12;
const int rightEchoPin = 13;

const int timeoutBetweenPulses = 30000L;

void setupSensors() {
  pinMode(forwardTrigPin, OUTPUT);  // Trigger sends the pulse
  pinMode(forwardEchoPin, INPUT);   // Echo receives the reflection
  pinMode(leftTrigPin, OUTPUT);     // Trigger sends the pulse
  pinMode(leftEchoPin, INPUT);      // Echo receives the reflection
  pinMode(rightTrigPin, OUTPUT);    // Trigger sends the pulse
  pinMode(rightEchoPin, INPUT);     // Echo receives the reflection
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

  // Convert to centimeters (sound ~0.0343 cm/µs, halved for round trip)
  return duration * 0.0343 / 2;
}

// Forward sensor
int getFrontDistance() {
  return CalculateDistanceFroSensor(forwardTrigPin, forwardEchoPin);
}

// Left sensor
int getLeftDistance() {
  return CalculateDistanceFroSensor(leftTrigPin, leftEchoPin);
}

// Right sensor
int getRightDistance() {
  return CalculateDistanceFroSensor(rightTrigPin, rightEchoPin);
}