// placeholder variables
const int forwardTrigPin = 9;
const int forwardEchoPin = 10;
const int leftTrigPin = 11;
const int leftEchoPin = 12;

void setup() {
  pinMode(forwardTrigPin, OUTPUT);  // Trigger sends the pulse
  pinMode(forwardEchoPin, INPUT);   // Echo receives the reflection
  pinMode(leftTrigPin, OUTPUT);     // Trigger sends the pulse
  pinMode(leftEchoPin, INPUT);      // Echo receives the reflection
  Serial.begin(9600);               // Start serial monitor
}

void loop() {
  distanceFromFront = CalculateDistanceFroSensor(forwardTrigPin, forwardEchoPin);
  distanceFromLeft = CalculateDistanceFroSensor(leftTrigPin, leftEchoPin);
  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");
}

// in cm
int CalculateDistanceFroSensor(int triggerPin, int EchoPin) {
  // Make sure trigger is clear
  digitalWrite(forwardTrigPin, LOW);
  delayMicroseconds(2);

  // Send a 10 µs HIGH pulse
  digitalWrite(forwardTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(forwardTrigPin, LOW);

  // Time how long the echo stays HIGH (microseconds)
  duration = pulseIn(forwardEchoPin, HIGH);

  // Convert to centimeters (sound ~0.034 cm/µs, halved for round trip)
  return duration * 0.034 / 2;
}