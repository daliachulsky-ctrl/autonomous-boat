
#include <Math.h>

// ---- Left BTS7960 driver ----
const int leftEngineRPwm = 16;     // forward PWM
const int leftEngineLPwm = 17;     // backward PWM
const int leftEngineREnable = 19;  // enable right half-bridge
const int leftEngineLEnable = 18;  // enable left half-bridge

// ---- Right BTS7960 driver ----
const int rightEngineRPwm = 26;
const int rightEngineLPwm = 25;
const int rightEngineREnable = 33;
const int rightEngineLEnable = 32;

// how finely tuned the speed is
const int speedResolution = 8;
const int frequency = 20000;
const int maxDuty = (1 << speedResolution) - 1;  // 255 at 8-bit, not 256

Direction lastDirection = DIR_FORWARD;
bool hasMoved = false;
const int brakePulseMs = 120;       // how long to counter-move before stopping
const int brakeDuty = maxDuty / 2;  // half speed is usually enough

void setupEngines() {
  // Enables are inputs to the BTS7960: HIGH = bridge active
  pinMode(leftEngineREnable, OUTPUT);
  pinMode(leftEngineLEnable, OUTPUT);
  pinMode(rightEngineREnable, OUTPUT);
  pinMode(rightEngineLEnable, OUTPUT);

  digitalWrite(leftEngineREnable, LOW);
  digitalWrite(leftEngineLEnable, LOW);
  digitalWrite(rightEngineREnable, LOW);
  digitalWrite(rightEngineLEnable, LOW);

  bool isLeftEngineSetupSuccessful =
    ledcAttach(leftEngineRPwm, frequency, speedResolution) && ledcAttach(leftEngineLPwm, frequency, speedResolution);

  if (!isLeftEngineSetupSuccessful) {
    printToBluetooth("failed to attach left engine, pins %d/%d, frequency %d, resolution: %d\n",
                     leftEngineRPwm, leftEngineLPwm, frequency, speedResolution);
  }

  bool isRightEngineSetupSuccessful =
    ledcAttach(rightEngineRPwm, frequency, speedResolution) && ledcAttach(rightEngineLPwm, frequency, speedResolution);

  if (!isRightEngineSetupSuccessful) {
    printToBluetooth("failed to attach right engine, pins %d/%d, frequency %d, resolution: %d\n",
                     rightEngineRPwm, rightEngineLPwm, frequency, speedResolution);
  }
}

// ---------- Single engine control ----------

void MoveLeftEngineLeft(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("left duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  digitalWrite(leftEngineREnable, HIGH);
  digitalWrite(leftEngineLEnable, HIGH);
  ledcWrite(leftEngineRPwm, 0);
  ledcWrite(leftEngineLPwm, duty);
}

void MoveLeftEngineRight(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("left duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  digitalWrite(leftEngineREnable, HIGH);
  digitalWrite(leftEngineLEnable, HIGH);
  ledcWrite(leftEngineRPwm, duty);
  ledcWrite(leftEngineLPwm, 0);
}

void MoveRightEngineRight(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("right duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  digitalWrite(rightEngineREnable, HIGH);
  digitalWrite(rightEngineLEnable, HIGH);
  ledcWrite(rightEngineRPwm, duty);
  ledcWrite(rightEngineLPwm, 0);
}

void MoveRightEngineLeft(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("right duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  digitalWrite(rightEngineREnable, HIGH);
  digitalWrite(rightEngineLEnable, HIGH);
  ledcWrite(rightEngineRPwm, 0);
  ledcWrite(rightEngineLPwm, duty);
}

void StopLeftEngine() {
  ledcWrite(leftEngineRPwm, 0);
  ledcWrite(leftEngineLPwm, 0);
  digitalWrite(leftEngineREnable, LOW);
  digitalWrite(leftEngineLEnable, LOW);
}

void StopRightEngine() {
  ledcWrite(rightEngineRPwm, 0);
  ledcWrite(rightEngineLPwm, 0);
  digitalWrite(rightEngineREnable, LOW);
  digitalWrite(rightEngineLEnable, LOW);
}


// ---------- Ship-level control ----------

void MoveBackward(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  lastDirection = DIR_BACKWARD;
  hasMoved = true;
  MoveLeftEngineLeft(duty);
  MoveRightEngineRight(duty);
  printToBluetooth("The ship is moving forward\n");
}

void MoveForward(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  lastDirection = DIR_FORWARD;
  hasMoved = true;
  MoveLeftEngineRight(duty);
  MoveRightEngineLeft(duty);
  printToBluetooth("The ship is moving backward\n");
}

void MoveLeft() {
  if (turnSpeedMain < 0 || turnSpeedMain > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", turnSpeedMain);
    return;
  }
  lastDirection = DIR_LEFT;
  hasMoved = true;
  MoveLeftEngineLeft(turnSpeedMain);
  MoveRightEngineLeft(turnSpeedSecondary);

  printToBluetooth("The ship is moving left at duty left %d and duty right %d \n", turnSpeedMain, turnSpeedSecondary);
}

void MoveRight() {
  if (turnSpeedMain < 0 || turnSpeedMain > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", turnSpeedMain);
    return;
  }
  lastDirection = DIR_RIGHT;
  hasMoved = true;
  MoveRightEngineRight(turnSpeedMain);
  MoveLeftEngineRight(turnSpeedSecondary);

  printToBluetooth("The ship is moving right at duty left %d and duty right %d \n", turnSpeedSecondary, turnSpeedMain);
}

void BrakeBeforeStop() {
  if (!hasMoved) {
    return;
  }

  switch (lastDirection) {
    case DIR_FORWARD:
      MoveLeftEngineLeft(brakeDuty);
      MoveRightEngineRight(brakeDuty);
      break;

    case DIR_BACKWARD:
      MoveLeftEngineRight(brakeDuty);
      MoveRightEngineLeft(brakeDuty);
      break;

    case DIR_LEFT:
      MoveLeftEngineRight(brakeDuty);
      MoveRightEngineRight(brakeDuty);
      break;

    case DIR_RIGHT:
      MoveLeftEngineLeft(brakeDuty);
      MoveRightEngineLeft(brakeDuty);
      break;
  }

  delay(brakePulseMs);
  hasMoved = false;
}
void Stop() {
  printToBluetooth("stopping the ship\n");
  BrakeBeforeStop();

  StopLeftEngine();
  StopRightEngine();
  printToBluetooth("The ship has stopped\n");
}