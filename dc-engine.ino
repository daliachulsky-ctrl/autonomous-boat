
// TODO: speed no more than 70%
#include <Math.h>
//dc engines
const int leftForwardPin = 1;
const int leftBackwardPin = 2;

const int rightForwardPin = 3;
const int rightBackwardPin = 4;

const int leftSpeedPin = 5;
const int rightSpeedPin = 6;

// how finely tuned the speed is
const int speedResolution = 8;
const int frequency = 20000;

void setupEngines() {
  pinMode(leftForwardPin, OUTPUT);
  pinMode(leftBackwardPin, OUTPUT);

  pinMode(rightForwardPin, OUTPUT);
  pinMode(rightBackwardPin, OUTPUT);

  bool isLeftEngineSetupSuccessful = ledcAttach(leftSpeedPin, frequency, speedResolution);

  if (!isLeftEngineSetupSuccessful) {
    Serial.printf("failed to attach left engine, with pin number %d, frequency %d , resolution: %d \n", leftSpeedPin, frequency, speedResolution);
  }

  bool isRightEngineSetupSuccessful = ledcAttach(rightSpeedPin, frequency, speedResolution);

  if (!isRightEngineSetupSuccessful) {
    Serial.printf("failed to attach right engine, with pin number %d, frequency %d , resolution: %d \n", leftSpeedPin, frequency, speedResolution);
  }
}

void MoveLeftEngineForward(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("left duty %d isn't within resolution boundaries\n", duty);
    return;
  }

  digitalWrite(leftForwardPin, HIGH);
  digitalWrite(leftBackwardPin, LOW);
  ledcWrite(leftSpeedPin, duty);
}

void MoveLeftEngineBackward(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("left duty %d isn't within resolution boundaries\n", duty);
    return;
  }

  digitalWrite(leftForwardPin, LOW);
  digitalWrite(leftBackwardPin, HIGH);
  ledcWrite(leftSpeedPin, duty);
}

void MoveRightEngineForward(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("right duty %d isn't within resolution boundaries\n", duty);
    return;
  }

  digitalWrite(rightForwardPin, HIGH);
  digitalWrite(rightBackwardPin, LOW);
  ledcWrite(rightSpeedPin, duty);
}

void MoveRightEngineBackward(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("right duty %d isn't within resolution boundaries\n", duty);
    return;
  }

  digitalWrite(rightForwardPin, LOW);
  digitalWrite(rightBackwardPin, HIGH);
  ledcWrite(rightSpeedPin, duty);
}

void StopLeftEngine() {
  digitalWrite(leftForwardPin, LOW);
  digitalWrite(leftBackwardPin, LOW);
  ledcWrite(leftSpeedPin, 0);
}

void StopRightEngine() {
  digitalWrite(rightForwardPin, LOW);
  digitalWrite(rightBackwardPin, LOW);
  ledcWrite(rightSpeedPin, 0);
}
void MoveForward(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("duty %d isn't within resolution boundries", duty);
    return;
  }

  digitalWrite(leftForwardPin, HIGH);
  digitalWrite(rightForwardPin, HIGH);

  ledcWrite(leftSpeedPin, duty);
  ledcWrite(rightSpeedPin, duty);
  Serial.printf("The ship is moving forward");
}

void MoveBackward(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("duty %d isn't within resolution boundries", duty);
    return;
  }

  digitalWrite(leftBackwardPin, HIGH);
  digitalWrite(rightBackwardPin, HIGH);

  ledcWrite(leftSpeedPin, duty);
  ledcWrite(rightSpeedPin, duty);
  Serial.printf("The ship is moving backward");
}

void MoveLeft(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("duty %d isn't within resolution boundries", duty);
    return;
  }
  digitalWrite(leftForwardPin, HIGH);

  ledcWrite(leftSpeedPin, duty);
  Serial.printf("The ship is moving left");
}

void MoveRight(int duty) {
  if (duty < 0 || duty > pow(2, speedResolution)) {
    Serial.printf("duty %d isn't within resolution boundries", duty);
    return;
  }
  digitalWrite(rightForwardPin, HIGH);

  ledcWrite(rightSpeedPin, duty);
  Serial.printf("The ship is moving right");
}

void Stop() {

  Serial.printf("stopping the ship");

  digitalWrite(rightForwardPin, LOW);
  digitalWrite(rightBackwardPin, LOW);
  digitalWrite(leftForwardPin, LOW);
  digitalWrite(leftBackwardPin, LOW);


  ledcWrite(rightSpeedPin, 0);
  ledcWrite(leftSpeedPin, 0);

  Serial.printf("The ship has stopped");
}
