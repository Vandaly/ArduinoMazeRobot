#include <Arduino.h>

const int ENA = 10;
const int IN1 = 9;
const int IN2 = 8;

const int IN3 = 7;
const int IN4 = 6;
const int ENB = 5;

// Ultrasonic sensor wiring:
// Physical left side uses trig D2, echo D3
// Front uses trig D4, echo D11
// Physical right side uses trig D12, echo D13
const int PHYSICAL_LEFT_TRIG_PIN = 2;
const int PHYSICAL_LEFT_ECHO_PIN = 3;
const int FRONT_TRIG_PIN = 4;
const int FRONT_ECHO_PIN = 11;
const int PHYSICAL_RIGHT_TRIG_PIN = 12;
const int PHYSICAL_RIGHT_ECHO_PIN = 13;

const int MOTOR_SPEED = 100;
const int WALL_DISTANCE_CM = 20;

void moveForward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  // Left motor forward, right motor backward for a pivot turn.
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  // Right motor forward, left motor backward for a pivot turn.
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

long readDistanceCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) {
    // No echo received (out of range or disconnected sensor).
    return -1;
  }

  return duration / 58;
}

void printDistance(const char *label, long distanceCm) {
  Serial.print(label);
  Serial.print(": ");
  if (distanceCm < 0) {
    Serial.print("no echo");
  } else {
    Serial.print(distanceCm);
    Serial.print(" cm");
  }
  Serial.print("  ");
}

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  pinMode(PHYSICAL_LEFT_TRIG_PIN, OUTPUT);
  pinMode(PHYSICAL_LEFT_ECHO_PIN, INPUT);
  pinMode(FRONT_TRIG_PIN, OUTPUT);
  pinMode(FRONT_ECHO_PIN, INPUT);
  pinMode(PHYSICAL_RIGHT_TRIG_PIN, OUTPUT);
  pinMode(PHYSICAL_RIGHT_ECHO_PIN, INPUT);

  Serial.begin(9600);
  delay(500);

  // full speed
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);

  moveForward();
}

void loop() {
  long leftDistance = readDistanceCm(PHYSICAL_LEFT_TRIG_PIN, PHYSICAL_LEFT_ECHO_PIN);
  long frontDistance = readDistanceCm(FRONT_TRIG_PIN, FRONT_ECHO_PIN);
  long rightDistance = readDistanceCm(PHYSICAL_RIGHT_TRIG_PIN, PHYSICAL_RIGHT_ECHO_PIN);

  printDistance("L", leftDistance);
  printDistance("F", frontDistance);
  printDistance("R", rightDistance);

  // If the front is blocked, turn toward the open side.
  if (frontDistance > 0 && frontDistance <= WALL_DISTANCE_CM) {
    stopMotors();
    delay(80);
    if (leftDistance > rightDistance) {
      turnLeft();
      Serial.println("-> turn left");
    } else {
      turnRight();
      Serial.println("-> turn right");
    }
    delay(350);
    moveForward();
  } else if (leftDistance > 0 && leftDistance <= WALL_DISTANCE_CM) {
    stopMotors();
    delay(50);
    turnRight();
    Serial.println("-> avoid left wall");
    delay(180);
    moveForward();
  } else if (rightDistance > 0 && rightDistance <= WALL_DISTANCE_CM) {
    stopMotors();
    delay(50);
    turnLeft();
    Serial.println("-> avoid right wall");
    delay(180);
    moveForward();
  } else {
    moveForward();
    Serial.println("-> forward");
  }

  delay(60);
}