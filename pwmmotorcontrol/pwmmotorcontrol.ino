const int IN1 = 3;
const int IN2 = 5;

String inputString = "";
int motorSpeed = 0;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  Serial.begin(115200);
  Serial.println("Enter speed between -255 and 255:");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      motorSpeed = inputString.toInt();
      motorSpeed = constrain(motorSpeed, -255, 255);
      Serial.print("Setting motor speed to: ");
      Serial.println(motorSpeed);
      setMotorSpeed(motorSpeed);
      inputString = "";
    } else {
      inputString += c;
    }
  }
}

void setMotorSpeed(int speed) {
  if (speed > 0) {
    analogWrite(IN1, speed);
    digitalWrite(IN2, LOW);
  } else if (speed < 0) {
    digitalWrite(IN1, LOW);
    analogWrite(IN2, -speed);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
}
