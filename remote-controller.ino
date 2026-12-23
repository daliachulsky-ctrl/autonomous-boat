
// moving between autonomous and remote
// operate dc engine



void setupRemote() {
  pinMode(servoChannel, INPUT);
  pinMode(rightDcEngineChannel, INPUT);
  pinMode(leftDcEngineChannel, INPUT);
  pinMode(overrideSwitchChannel,INPUT);
}


volatile bool remoteOverrideActiveFlag = false;

void ARDUINO_ISR_ATTR onRemoteSwitchChange() {
  remoteOverrideActiveFlag = digitalRead(overrideSwitchChannel);
}

int readChannel(int pin) {
  int value = pulseIn(pin, HIGH, 25000);
  if (value < 800 || value > 2200) return 1500;
  return value;
}

void operateServo() {
  int servoValue = readChannel(servoChannel);

  if (servoValue == 0) {
    Serial.print("no signal to servo, remote is to far or not operating");
  }
  Serial.printf("steering servo with signal %d \n", servoValue);
  doorServo.writeMicroseconds(servoValue);
}