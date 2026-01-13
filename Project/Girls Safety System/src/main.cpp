#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// -------- PIN DEFINITIONS --------
#define BTN        13
#define MOTOR      33
#define RED_LED    25
#define GREEN_LED  26
#define BLUE_LED   27

// -------- MPU OBJECT --------
Adafruit_MPU6050 mpu;
bool mpu_ok = false;

// -------- STATE FLAGS --------
bool btnLocked = false;
bool joltLock = false;

// -------- VARIABLES --------
float lastAccel = 0;

// -------- RGB FUNCTION --------
void setRGB(bool r, bool g, bool b) {
  digitalWrite(RED_LED, r);
  digitalWrite(GREEN_LED, g);
  digitalWrite(BLUE_LED, b);
}

// -------- MOTOR FUNCTION --------
void vibrate(int ms) {
  digitalWrite(MOTOR, HIGH);
  delay(ms);
  digitalWrite(MOTOR, LOW);
}

// -------- SETUP --------
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(BTN, INPUT_PULLUP);
  pinMode(MOTOR, OUTPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  // Default RED
  setRGB(HIGH, LOW, LOW);

  // MPU6050
  Wire.begin(21, 22);
  if (mpu.begin()) {
    mpu_ok = true;
    Serial.println("MPU6050 Connected");
  } else {
    Serial.println("MPU6050 Not Found");
  }

  Serial.println("System Ready");
}

// -------- LOOP --------
void loop() {

  // ===== BUTTON PRESS → GREEN =====
  if (digitalRead(BTN) == LOW && !btnLocked) {
    btnLocked = true;
    Serial.println("Button Pressed");

    setRGB(LOW, HIGH, LOW);   // GREEN
    vibrate(700);
  }

  // ===== BUTTON RELEASE → RED =====
  if (digitalRead(BTN) == HIGH && btnLocked) {
    btnLocked = false;
    Serial.println("Button Released");

    setRGB(HIGH, LOW, LOW);   // RED
  }

  // ===== SUDDEN JOLT DETECTION =====
  if (mpu_ok) {
    sensors_event_t a, g, t;
    mpu.getEvent(&a, &g, &t);

    float accelMag = sqrt(
      a.acceleration.x * a.acceleration.x +
      a.acceleration.y * a.acceleration.y +
      a.acceleration.z * a.acceleration.z
    );

    float diff = abs(accelMag - lastAccel);

    // ---- JOLT THRESHOLD ----
    if (diff > 6.0 && !joltLock) {   // adjust 5–8 if needed
      joltLock = true;
      Serial.println("SUDDEN JOLT DETECTED");

      setRGB(LOW, LOW, HIGH);   // BLUE
      vibrate(600);
    }

    if (diff < 2.0) {
      joltLock = false;
      setRGB(HIGH, LOW, LOW);   // RED
    }

    lastAccel = accelMag;
  }

  delay(50);
}