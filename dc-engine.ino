// TODO: cap speed at no more than 70% (max duty ≈ 178 of 255 at 8-bit)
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

void MoveLeftEngineForward(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("left duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  digitalWrite(leftEngineREnable, HIGH);
  digitalWrite(leftEngineLEnable, HIGH);
  ledcWrite(leftEngineRPwm, duty);
  ledcWrite(leftEngineLPwm, 0);
}

void MoveLeftEngineBackward(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("left duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  digitalWrite(leftEngineREnable, HIGH);
  digitalWrite(leftEngineLEnable, HIGH);
  ledcWrite(leftEngineRPwm, 0);
  ledcWrite(leftEngineLPwm, duty);
}

void MoveRightEngineForward(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("right duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  digitalWrite(rightEngineREnable, HIGH);
  digitalWrite(rightEngineLEnable, HIGH);
  ledcWrite(rightEngineRPwm, duty);
  ledcWrite(rightEngineLPwm, 0);
}

void MoveRightEngineBackward(int duty) {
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

void MoveForward(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  MoveLeftEngineForward(duty);
  MoveRightEngineForward(duty);
  printToBluetooth("The ship is moving forward\n");
}

void MoveBackward(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  MoveLeftEngineBackward(duty);
  MoveRightEngineBackward(duty);
  printToBluetooth("The ship is moving backward\n");
}

void MoveLeft(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  StopRightEngine();
  MoveLeftEngineForward(duty);
  printToBluetooth("The ship is moving left\n");
}

void MoveRight(int duty) {
  if (duty < 0 || duty > maxDuty) {
    printToBluetooth("duty %d isn't within resolution boundaries\n", duty);
    return;
  }
  StopLeftEngine();
  MoveRightEngineForward(duty);
  printToBluetooth("The ship is moving right\n");
}

void Stop() {
  printToBluetooth("stopping the ship\n");
  StopLeftEngine();
  StopRightEngine();
  printToBluetooth("The ship has stopped\n");
}