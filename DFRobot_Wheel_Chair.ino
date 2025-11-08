#include "DFRobot_DF2301Q.h"

// Voice recognition setup
DFRobot_DF2301Q_I2C DF2301Q;

// Motor driver pins (unchanged)
#define LPWM_L 3
#define RPWM_L 9
#define LPWM_R 10
#define RPWM_R 11

// Joystick pins
#define JOY_X A0
#define JOY_Y A1

// Global flag
bool isMoving = false;

// Function prototypes
void moveForward();
void moveBackward();
void smallLeft();
void smallRight();
void stopMotors();

void setup() {
  Serial.begin(115200);

  // Initialize I2C voice module
  while (!(DF2301Q.begin())) {
    Serial.println("Communication with device failed, please check connection");
    delay(3000);
  }
  Serial.println("Begin ok!");
  DF2301Q.setVolume(7);
  DF2301Q.setMuteMode(0);
  DF2301Q.setWakeTime(15);

  // Motor pins
  pinMode(LPWM_L, OUTPUT);
  pinMode(RPWM_L, OUTPUT);
  pinMode(LPWM_R, OUTPUT);
  pinMode(RPWM_R, OUTPUT);

  // Joystick pins
  pinMode(JOY_X, INPUT);
  pinMode(JOY_Y, INPUT);
}

void loop() {
  // Check for voice commands
  uint8_t cmd = DF2301Q.getCMDID();

  if (!isMoving && cmd != 0) {
    Serial.print("CMDID = ");
    Serial.println(cmd);

    switch (cmd) {
      case 5: moveForward(); break;
      case 6: moveBackward(); break;
      case 7: smallLeft(); break;
      case 8: smallRight(); break;
      default: break;
    }
  }

  // Check joystick only if motors are not running
  if (!isMoving) {
    int xVal = analogRead(JOY_X);
    int yVal = analogRead(JOY_Y);
    Serial.print("X:");
    Serial.print(xVal);
    Serial.print("Y:");
    Serial.println(yVal);

    if (yVal > 800) {
      Serial.println("Joystick Forward");
      moveForward();
    } 
    else if (yVal < 200) {
      Serial.println("Joystick Backward");
      moveBackward();
    } 
    else if (xVal < 200) {
      Serial.println("Joystick Left");
      smallLeft();
    } 
    else if (xVal > 800) {
      Serial.println("Joystick Right");
      smallRight();
    }
  }

  delay(100);
}

// ========== Movement functions ==========

void moveForward() {
  isMoving = true;
  Serial.println("Moving Forward");
  analogWrite(LPWM_L, 100);
  analogWrite(RPWM_L, 0);
  analogWrite(LPWM_R, 100);
  analogWrite(RPWM_R, 0);
  delay(3000);
  stopMotors();
}

void moveBackward() {
  isMoving = true;
  Serial.println("Moving Backward");
  analogWrite(LPWM_L, 0);
  analogWrite(RPWM_L, 100);
  analogWrite(LPWM_R, 0);
  analogWrite(RPWM_R, 100);
  delay(3000);
  stopMotors();
}

void smallLeft() {
  isMoving = true;
  Serial.println("Turning Left");
  analogWrite(LPWM_L, 0);
  analogWrite(RPWM_L, 100);
  analogWrite(LPWM_R, 100);
  analogWrite(RPWM_R, 0);
  delay(3000);
  stopMotors();
}

void smallRight() {
  isMoving = true;
  Serial.println("Turning Right");
  analogWrite(LPWM_L, 100);
  analogWrite(RPWM_L, 0);
  analogWrite(LPWM_R, 0);
  analogWrite(RPWM_R, 100);
  delay(3000);
  stopMotors();
}

void stopMotors() {
  analogWrite(LPWM_L, 0);
  analogWrite(RPWM_L, 0);
  analogWrite(LPWM_R, 0);
  analogWrite(RPWM_R, 0);
  isMoving = false;
  Serial.println("Stopped");
}