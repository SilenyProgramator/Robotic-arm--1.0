#include <ESP32Servo.h>

Servo baseServo;     
Servo armServo;      

const int joyX = 34;
const int joyButton = 32;

const int basePin = 12;
const int armPin = 14;

void setup() {
  Serial.begin(115200);
  pinMode(joyButton, INPUT_PULLUP);

  baseServo.attach(basePin);
  armServo.attach(armPin);

  // Neutral positions
  baseServo.write(90);
  armServo.write(90);
  Serial.println("Robotic Arm ready and idle");
}

void loop() {
  int xVal = analogRead(joyX);
  bool pressed = digitalRead(joyButton) == LOW;

  // Map joystick full range to 0–180°
  int baseAngle = map(xVal, 0, 4095, 0, 180);

  // Optional: small deadzone to avoid twitching
  int center = 2048;
  int deadzone = 200;
  if (xVal > center - deadzone && xVal < center + deadzone) {
    baseAngle = 90; // stay centered
  }

  baseServo.write(baseAngle);

  // Arm servo moves only when button pressed
  if (pressed) {
    armServo.write(150); // lift arm
  } else {
    armServo.write(90);  // return down
  }

  delay(20);
}
