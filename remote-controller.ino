
// moving between autonomous and remote
// operate dc engine
const int servoChannel = 2;
const int rightDcEngineChannel = 4;
const int leftDcEngineChannel = 3;

Servo doorServo;


void setupRemote() {
  pinMode(servoChannel, INPUT);
  pinMode(rightDcEngineChannel, INPUT);
  pinMode(leftDcEngineChannel, INPUT);

}

int readChannel(int pin) {
  int value = pulseIn(pin, HIGH, 25000);
  if (value < 800 || value > 2200) return 1500;
  return value;
}

// TODO: move based on speed from remote
void setMotor(int speed, int in1, int in2, int pwmPin) {
  speed = constrain(speed, -255, 255);

  if (speed > 15) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    ledcWrite(pwmPin, speed);
  } else if (speed < -15) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    ledcWrite(pwmPin, -speed);
  } else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    ledcWrite(pwmPin, 0);
  }
}






void operateServo() {
  int servoValue = readChannel(servoChannel);

  if (servoValue == 0) {
    Serial.print("no signal to servo, remote is to far or not operating");
  }
  Serial.printf("steering servo with signal %d \n", servoValue);
  doorServo.writeMicroseconds(servoSignal);
}