/*
  MultiServo.ino
  ──────────────
  Two servos moving simultaneously with different easing types,
  using the non-blocking API. Because update() is non-blocking,
  both servos are driven independently in the same loop.

  Wiring:
    Servo A Signal → Pin 9
    Servo B Signal → Pin 10
*/

#include <ServoEasing.h>

ServoEasing servoA;
ServoEasing servoB;

void setup() {
    Serial.begin(9600);

    servoA.attach(9);
    servoB.attach(10);

    servoA.write(0);
    servoB.write(180);
    delay(500);

    // Servo A: slow cubic ease-in-out
    servoA.startEaseTo(180, 2000, EASE_CUBIC_IN_OUT);
    // Servo B: fast bounce-out going the other way
    servoB.startEaseTo(0, 1200, EASE_BOUNCE_OUT);

    Serial.println("Both servos moving...");
}

void loop() {
    bool aMoving = servoA.update();
    bool bMoving = servoB.update();

    // When both are done, swap targets and restart
    static bool phase = false;
    if (!aMoving && !bMoving) {
        phase = !phase;
        if (phase) {
            servoA.startEaseTo(0,   1500, EASE_ELASTIC_OUT);
            servoB.startEaseTo(180, 800,  EASE_BACK_OUT);
        } else {
            servoA.startEaseTo(180, 2000, EASE_CUBIC_IN_OUT);
            servoB.startEaseTo(0,   1200, EASE_BOUNCE_OUT);
        }
        Serial.println("Phase swapped!");
    }

    delay(10);  // Small delay keeps CPU overhead low
}
