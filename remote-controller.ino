
// moving between autonomous and remote
// operate dc engine

// 8-bit resolution -> 0..255, limited to 70%.
const int maxEngineDuty = ((1 << speedResolution) - 1) * 0.70;  // about 178

// Convert a PWM value into a duty value.
// threshold is the start of the movement range,
// endpoint is full stick in that direction.
int pwmToDuty(int value, int threshold, int endpoint) {
  int span = abs(endpoint - threshold);
  if (span == 0) return 0;

  int magnitude = abs(value - threshold);
  int duty = (long)magnitude * maxEngineDuty / span;

  return constrain(duty, 0, maxEngineDuty);
}
void setupRemote() {
  pinMode(servoChannel, INPUT);
  pinMode(rightDcEngineChannel, INPUT);
  pinMode(leftDcEngineChannel, INPUT);
  pinMode(overrideSwitchChannel, INPUT);
}



void ARDUINO_ISR_ATTR onRemoteSwitchChange() {
  remoteOverrideActiveFlag = digitalRead(overrideSwitchChannel);
}

int readChannel(int pin) {
  int value = pulseIn(pin, HIGH, 25000);
  if (value < 800 || value > 2200) return 1500;
  return value;
}

// Thresholds for each engine channel.
const int leftLowThreshold  = 1400;
const int leftHighThreshold = 1600;

const int rightLowThreshold  = 1400;
const int rightHighThreshold = 1600;









void setLeftEngine(int direction, int duty) {
  if (direction > 0) {
    MoveLeftEngineForward(duty);
  } else if (direction < 0) {
    MoveLeftEngineBackward(duty);
  } else {
    StopLeftEngine();
  }
}

void setRightEngine(int direction, int duty) {
  if (direction > 0) {
    MoveRightEngineForward(duty);
  } else if (direction < 0) {
    MoveRightEngineBackward(duty);
  } else {
    StopRightEngine();
  }
}

void operateDCEngines() {
  int leftValue  = readChannel(leftDcEngineChannel);
  int rightValue = readChannel(rightDcEngineChannel);

  int leftDirection  = 0;
  int rightDirection = 0;
  int leftDuty       = 0;
  int rightDuty      = 0;

  if (leftValue >= leftHighThreshold) {
    leftDirection = 1;
    leftDuty = pwmToDuty(leftValue, leftHighThreshold, 2000);
  } else if (leftValue <= leftLowThreshold) {
    leftDirection = -1;
    leftDuty = pwmToDuty(leftValue, leftLowThreshold, 1000);
  }

  if (rightValue >= rightHighThreshold) {
    rightDirection = 1;
    rightDuty = pwmToDuty(rightValue, rightHighThreshold, 2000);
  } else if (rightValue <= rightLowThreshold) {
    rightDirection = -1;
    rightDuty = pwmToDuty(rightValue, rightLowThreshold, 1000);
  }

  setLeftEngine(leftDirection, leftDuty);
  setRightEngine(rightDirection, rightDuty);

  printToBluetooth(
    "Left: %d -> dir %d duty %d | Right: %d -> dir %d duty %d\n",
    leftValue, leftDirection, leftDuty,
    rightValue, rightDirection, rightDuty
  );
}
void operateServo() {
  int servoValue = readChannel(servoChannel);

  if (servoValue == 0) {
    Serial.print("no signal to servo, remote is to far or not operating");
  }
  printToBluetooth("steering servo with signal %d \n", servoValue);
  doorServo.writeMicroseconds(servoValue);
}