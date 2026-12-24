#include <Servo.h>

// Pins
const int TRIG_PIN  = 13;
const int ECHO_PIN  = 12;
const int ENA       = 3;    // Motor A speed
const int IN1       = 6;    // Motor A direction
const int IN2       = 5;    // Motor A direction
const int ENB       = 11;   // Motor B speed
const int IN3       = 9;    // Motor B direction
const int IN4       = 10;   // Motor B direction
const int SERVO_PIN = 8;

// Settings
const int   SPEED       = 200;    // motor speed
const int   BLIND_TIME  = 3500;   // ms before sensor is used
const float STOP_CM     = 12.0;   // stop distance in cm before wall
const int   SERVO_HOLD  = 5;      // holding ball angle
const int   SERVO_FLIP  = 130;    // flipping ball angle

Servo flipServo;

// Motors

void forward(int speed) {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void backward(int speed) {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void brake() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 255);   // brake
  analogWrite(ENB, 255);
}

// Ultrasonic

// Returns cm, or 999 if no echo
float distanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (us == 0) {
    return 999;
  } else {
    return us * 0.0345 / 2;
  }
}

// Serial output

// Prints message with timestamp
void logStep(const char *msg) {
  Serial.print("[");
  Serial.print(millis() / 1000.0);
  Serial.print(" s] ");
  Serial.println(msg);
}

void printDistance(float d) {
  Serial.print("    distance: ");
  if (d >= 999) {
    Serial.println("no echo");
  } else {
    Serial.print(d);
    Serial.println(" cm");
  }
}

// Run

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  brake();
  Serial.begin(9600);

  flipServo.write(SERVO_HOLD);
  flipServo.attach(SERVO_PIN);

  logStep("Starting in 2 s");
  delay(2000);                   // start delay

  // Drive over bump and ramp
  logStep("driving over bump and ramp");
  forward(SPEED);
  delay(BLIND_TIME);

  // Drive until wall is close
  logStep("approaching wall");
  forward(SPEED);
  while (true) {
    float d = distanceCm();
    printDistance(d);
    if (d <= STOP_CM) {
      break;
    }
    delay(40);
  }
  brake();
  logStep("wall detected");
  delay(400);

  // Flip ball
  logStep("flipping ball");
  flipServo.write(SERVO_FLIP);
  delay(1000);
  flipServo.write(SERVO_HOLD);

  // Reverse until powered off
  logStep("reversing");
  backward(SPEED);
}

void loop() {
}
