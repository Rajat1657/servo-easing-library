/*
  NonBlocking.ino
  ───────────────
  Shows how to move a servo without blocking the main loop,
  using startEaseTo() + update().

  While the servo is moving, an LED on pin 13 blinks freely —
  something that would be impossible with a blocking call.

  Wiring:
    Servo Signal → Pin 9
    LED          → Pin 13 (built-in on most boards)
*/

#include <ServoEasing.h>

ServoEasing myServo;

const uint8_t SERVO_PIN = 9;
const uint8_t LED_PIN   = 13;

void setup() {
    Serial.begin(9600);
    pinMode(LED_PIN, OUTPUT);

    myServo.attach(SERVO_PIN);
    myServo.write(0);
    delay(500);

    // Kick off a 2-second elastic-out move to 150°
    myServo.startEaseTo(150, 2000, EASE_ELASTIC_OUT);
    Serial.println("Non-blocking move started...");
}

unsigned long lastBlink = 0;
bool ledState = false;

void loop() {
    // Update the servo — must be called frequently (every few ms)
    bool stillMoving = myServo.update();

    // Blink LED every 100 ms regardless of servo state
    if (millis() - lastBlink >= 100) {
        lastBlink = millis();
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState);
    }

    // When the first move finishes, start the return journey
    static bool returned = false;
    if (!stillMoving && !returned) {
        returned = true;
        Serial.println("Move complete! Returning with Bounce Out...");
        myServo.startEaseTo(0, 1500, EASE_BOUNCE_OUT);
    }
}
