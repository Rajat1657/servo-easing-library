#ifndef SERVO_EASING_H
#define SERVO_EASING_H

#include <Arduino.h>
#include <Servo.h>

// Easing function type IDs
#define EASE_LINEAR           0
#define EASE_QUAD_IN          1
#define EASE_QUAD_OUT         2
#define EASE_QUAD_IN_OUT      3
#define EASE_CUBIC_IN         4
#define EASE_CUBIC_OUT        5
#define EASE_CUBIC_IN_OUT     6
#define EASE_QUART_IN         7
#define EASE_QUART_OUT        8
#define EASE_QUART_IN_OUT     9
#define EASE_QUINT_IN         10
#define EASE_QUINT_OUT        11
#define EASE_QUINT_IN_OUT     12
#define EASE_SINE_IN          13
#define EASE_SINE_OUT         14
#define EASE_SINE_IN_OUT      15
#define EASE_EXPO_IN          16
#define EASE_EXPO_OUT         17
#define EASE_EXPO_IN_OUT      18
#define EASE_CIRC_IN          19
#define EASE_CIRC_OUT         20
#define EASE_CIRC_IN_OUT      21
#define EASE_ELASTIC_IN       22
#define EASE_ELASTIC_OUT      23
#define EASE_ELASTIC_IN_OUT   24
#define EASE_BACK_IN          25
#define EASE_BACK_OUT         26
#define EASE_BACK_IN_OUT      27
#define EASE_BOUNCE_IN        28
#define EASE_BOUNCE_OUT       29
#define EASE_BOUNCE_IN_OUT    30

// Default step delay in milliseconds (controls speed resolution)
#define SERVO_EASING_DEFAULT_STEP_MS 20

class ServoEasing {
public:
    ServoEasing();

    // Attach servo to a pin (optionally set min/max pulse widths)
    void attach(uint8_t pin, int minPulse = 544, int maxPulse = 2400);

    // Detach servo
    void detach();

    // Immediately set position (no easing)
    void write(int angle);

    // Get current angle
    int read();

    // --------------------------------------------------
    // MAIN EASING CALL
    // easeTo(targetAngle, durationMs, easingType)
    //   - Blocks until movement is complete
    //   - easingType: one of the EASE_* constants above
    // --------------------------------------------------
    void easeTo(int targetAngle, unsigned int durationMs, uint8_t easingType = EASE_LINEAR);

    // Non-blocking version — call update() in your loop
    void startEaseTo(int targetAngle, unsigned int durationMs, uint8_t easingType = EASE_LINEAR);
    bool update();          // Returns true while still moving
    bool isMoving();

    // --------------------------------------------------
    // Individual easing math functions (static, reusable)
    // t = time fraction [0.0 .. 1.0]
    // Returns position fraction [0.0 .. 1.0]
    // --------------------------------------------------
    static float easeLinear(float t);

    static float easeInQuad(float t);
    static float easeOutQuad(float t);
    static float easeInOutQuad(float t);

    static float easeInCubic(float t);
    static float easeOutCubic(float t);
    static float easeInOutCubic(float t);

    static float easeInQuart(float t);
    static float easeOutQuart(float t);
    static float easeInOutQuart(float t);

    static float easeInQuint(float t);
    static float easeOutQuint(float t);
    static float easeInOutQuint(float t);

    static float easeInSine(float t);
    static float easeOutSine(float t);
    static float easeInOutSine(float t);

    static float easeInExpo(float t);
    static float easeOutExpo(float t);
    static float easeInOutExpo(float t);

    static float easeInCirc(float t);
    static float easeOutCirc(float t);
    static float easeInOutCirc(float t);

    static float easeInElastic(float t);
    static float easeOutElastic(float t);
    static float easeInOutElastic(float t);

    static float easeInBack(float t);
    static float easeOutBack(float t);
    static float easeInOutBack(float t);

    static float easeInBounce(float t);
    static float easeOutBounce(float t);
    static float easeInOutBounce(float t);

private:
    Servo _servo;

    int _startAngle;
    int _targetAngle;
    unsigned int _durationMs;
    uint8_t _easingType;
    unsigned long _startTime;
    bool _isMoving;

    float applyEasing(float t);
};

#endif // SERVO_EASING_H
