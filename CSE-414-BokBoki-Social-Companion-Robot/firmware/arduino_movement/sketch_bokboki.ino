#include <NewPing.h>

// HC-SR04 Ultrasonic Sensor
#define TRIGGER_PIN 3
#define ECHO_PIN    4
#define MAX_DISTANCE 200

// L298N Motor Driver pins
#define ENA 5
#define IN1 6
#define IN2 7

#define IN3 8
#define IN4 9
#define ENB 10

// Motor speed: 0 to 255
const int motorSpeed = 150;

// Distance thresholds in centimeters
const int STOP_DISTANCE = 7;
const int FOLLOW_DISTANCE = 15;

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopRobot();
}

void loop() {
  delay(50);

  unsigned int distance = sonar.ping_cm();

  Serial.print("Distance: ");
  if (distance == 0) {
    Serial.println("No echo detected");
  } else {
    Serial.print(distance);
    Serial.println(" cm");
  }

  // Stop if no object is detected or the object is too far away
  if (distance == 0 || distance > FOLLOW_DISTANCE) {
    stopRobot();
  }
  // Move backward if the object is too close
  else if (distance <= STOP_DISTANCE) {
    moveBackward();
  }
  // Move forward if the object is within the desired range
  else {
    moveForward();
  }
}

void moveForward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}