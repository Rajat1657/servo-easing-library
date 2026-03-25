#include "ServoEasing.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ─────────────────────────────────────────────
// Constructor / attach / detach / write / read
// ─────────────────────────────────────────────

ServoEasing::ServoEasing() : _startAngle(0), _targetAngle(0),
    _durationMs(0), _easingType(EASE_LINEAR),
    _startTime(0), _isMoving(false) {}

void ServoEasing::attach(uint8_t pin, int minPulse, int maxPulse) {
    _servo.attach(pin, minPulse, maxPulse);
}

void ServoEasing::detach() {
    _servo.detach();
}

void ServoEasing::write(int angle) {
    _isMoving = false;
    _startAngle = angle;
    _servo.write(angle);
}

int ServoEasing::read() {
    return _servo.read();
}

// ─────────────────────────────────────────────
// Blocking easeTo
// ─────────────────────────────────────────────

void ServoEasing::easeTo(int targetAngle, unsigned int durationMs, uint8_t easingType) {
    startEaseTo(targetAngle, durationMs, easingType);
    while (isMoving()) {
        update();
        delay(SERVO_EASING_DEFAULT_STEP_MS);
    }
}

// ─────────────────────────────────────────────
// Non-blocking startEaseTo + update
// ─────────────────────────────────────────────

void ServoEasing::startEaseTo(int targetAngle, unsigned int durationMs, uint8_t easingType) {
    _startAngle  = _servo.read();
    _targetAngle = constrain(targetAngle, 0, 180);
    _durationMs  = durationMs;
    _easingType  = easingType;
    _startTime   = millis();
    _isMoving    = true;
}

bool ServoEasing::update() {
    if (!_isMoving) return false;

    unsigned long elapsed = millis() - _startTime;

    if (elapsed >= _durationMs) {
        _servo.write(_targetAngle);
        _startAngle = _targetAngle;
        _isMoving = false;
        return false;
    }

    float t = (float)elapsed / (float)_durationMs;   // 0.0 → 1.0
    float easedT = applyEasing(t);
    int angle = (int)(_startAngle + easedT * (_targetAngle - _startAngle) + 0.5f);
    _servo.write(angle);
    return true;
}

bool ServoEasing::isMoving() {
    return _isMoving;
}

// ─────────────────────────────────────────────
// Internal dispatcher
// ─────────────────────────────────────────────

float ServoEasing::applyEasing(float t) {
    switch (_easingType) {
        case EASE_LINEAR:         return easeLinear(t);
        case EASE_QUAD_IN:        return easeInQuad(t);
        case EASE_QUAD_OUT:       return easeOutQuad(t);
        case EASE_QUAD_IN_OUT:    return easeInOutQuad(t);
        case EASE_CUBIC_IN:       return easeInCubic(t);
        case EASE_CUBIC_OUT:      return easeOutCubic(t);
        case EASE_CUBIC_IN_OUT:   return easeInOutCubic(t);
        case EASE_QUART_IN:       return easeInQuart(t);
        case EASE_QUART_OUT:      return easeOutQuart(t);
        case EASE_QUART_IN_OUT:   return easeInOutQuart(t);
        case EASE_QUINT_IN:       return easeInQuint(t);
        case EASE_QUINT_OUT:      return easeOutQuint(t);
        case EASE_QUINT_IN_OUT:   return easeInOutQuint(t);
        case EASE_SINE_IN:        return easeInSine(t);
        case EASE_SINE_OUT:       return easeOutSine(t);
        case EASE_SINE_IN_OUT:    return easeInOutSine(t);
        case EASE_EXPO_IN:        return easeInExpo(t);
        case EASE_EXPO_OUT:       return easeOutExpo(t);
        case EASE_EXPO_IN_OUT:    return easeInOutExpo(t);
        case EASE_CIRC_IN:        return easeInCirc(t);
        case EASE_CIRC_OUT:       return easeOutCirc(t);
        case EASE_CIRC_IN_OUT:    return easeInOutCirc(t);
        case EASE_ELASTIC_IN:     return easeInElastic(t);
        case EASE_ELASTIC_OUT:    return easeOutElastic(t);
        case EASE_ELASTIC_IN_OUT: return easeInOutElastic(t);
        case EASE_BACK_IN:        return easeInBack(t);
        case EASE_BACK_OUT:       return easeOutBack(t);
        case EASE_BACK_IN_OUT:    return easeInOutBack(t);
        case EASE_BOUNCE_IN:      return easeInBounce(t);
        case EASE_BOUNCE_OUT:     return easeOutBounce(t);
        case EASE_BOUNCE_IN_OUT:  return easeInOutBounce(t);
        default:                  return easeLinear(t);
    }
}

// ═════════════════════════════════════════════
// EASING FUNCTIONS  (all static)
// Reference: https://easings.net/
// ═════════════════════════════════════════════

float ServoEasing::easeLinear(float t) {
    return t;
}

// ── Quadratic ───────────────────────────────
float ServoEasing::easeInQuad(float t) {
    return t * t;
}
float ServoEasing::easeOutQuad(float t) {
    return t * (2.0f - t);
}
float ServoEasing::easeInOutQuad(float t) {
    return (t < 0.5f) ? 2.0f * t * t : -1.0f + (4.0f - 2.0f * t) * t;
}

// ── Cubic ───────────────────────────────────
float ServoEasing::easeInCubic(float t) {
    return t * t * t;
}
float ServoEasing::easeOutCubic(float t) {
    float f = t - 1.0f;
    return f * f * f + 1.0f;
}
float ServoEasing::easeInOutCubic(float t) {
    return (t < 0.5f) ? 4.0f * t * t * t
                       : (t - 1.0f) * (2.0f * t - 2.0f) * (2.0f * t - 2.0f) + 1.0f;
}

// ── Quartic ─────────────────────────────────
float ServoEasing::easeInQuart(float t) {
    return t * t * t * t;
}
float ServoEasing::easeOutQuart(float t) {
    float f = t - 1.0f;
    return 1.0f - f * f * f * f;
}
float ServoEasing::easeInOutQuart(float t) {
    if (t < 0.5f) return 8.0f * t * t * t * t;
    float f = t - 1.0f;
    return 1.0f - 8.0f * f * f * f * f;
}

// ── Quintic ─────────────────────────────────
float ServoEasing::easeInQuint(float t) {
    return t * t * t * t * t;
}
float ServoEasing::easeOutQuint(float t) {
    float f = t - 1.0f;
    return f * f * f * f * f + 1.0f;
}
float ServoEasing::easeInOutQuint(float t) {
    if (t < 0.5f) return 16.0f * t * t * t * t * t;
    float f = (2.0f * t) - 2.0f;
    return 0.5f * f * f * f * f * f + 1.0f;
}

// ── Sine ────────────────────────────────────
float ServoEasing::easeInSine(float t) {
    return 1.0f - cos(t * (float)M_PI / 2.0f);
}
float ServoEasing::easeOutSine(float t) {
    return sin(t * (float)M_PI / 2.0f);
}
float ServoEasing::easeInOutSine(float t) {
    return 0.5f * (1.0f - cos((float)M_PI * t));
}

// ── Exponential ─────────────────────────────
float ServoEasing::easeInExpo(float t) {
    return (t == 0.0f) ? 0.0f : pow(2.0f, 10.0f * t - 10.0f);
}
float ServoEasing::easeOutExpo(float t) {
    return (t == 1.0f) ? 1.0f : 1.0f - pow(2.0f, -10.0f * t);
}
float ServoEasing::easeInOutExpo(float t) {
    if (t == 0.0f) return 0.0f;
    if (t == 1.0f) return 1.0f;
    return (t < 0.5f) ? pow(2.0f, 20.0f * t - 10.0f) / 2.0f
                       : (2.0f - pow(2.0f, -20.0f * t + 10.0f)) / 2.0f;
}

// ── Circular ────────────────────────────────
float ServoEasing::easeInCirc(float t) {
    return 1.0f - sqrt(1.0f - t * t);
}
float ServoEasing::easeOutCirc(float t) {
    return sqrt((2.0f - t) * t);
}
float ServoEasing::easeInOutCirc(float t) {
    return (t < 0.5f) ? (1.0f - sqrt(1.0f - 4.0f * t * t)) / 2.0f
                       : (sqrt(-(2.0f * t - 3.0f) * (2.0f * t - 1.0f)) + 1.0f) / 2.0f;
}

// ── Elastic ─────────────────────────────────
float ServoEasing::easeInElastic(float t) {
    if (t == 0.0f || t == 1.0f) return t;
    return -pow(2.0f, 10.0f * t - 10.0f) * sin((t * 10.0f - 10.75f) * (2.0f * (float)M_PI) / 3.0f);
}
float ServoEasing::easeOutElastic(float t) {
    if (t == 0.0f || t == 1.0f) return t;
    return pow(2.0f, -10.0f * t) * sin((t * 10.0f - 0.75f) * (2.0f * (float)M_PI) / 3.0f) + 1.0f;
}
float ServoEasing::easeInOutElastic(float t) {
    if (t == 0.0f || t == 1.0f) return t;
    float s = (2.0f * (float)M_PI) / 4.5f;
    return (t < 0.5f)
        ? -(pow(2.0f, 20.0f * t - 10.0f) * sin((20.0f * t - 11.125f) * s)) / 2.0f
        :  (pow(2.0f, -20.0f * t + 10.0f) * sin((20.0f * t - 11.125f) * s)) / 2.0f + 1.0f;
}

// ── Back ────────────────────────────────────
float ServoEasing::easeInBack(float t) {
    const float c1 = 1.70158f;
    const float c3 = c1 + 1.0f;
    return c3 * t * t * t - c1 * t * t;
}
float ServoEasing::easeOutBack(float t) {
    const float c1 = 1.70158f;
    const float c3 = c1 + 1.0f;
    float f = t - 1.0f;
    return 1.0f + c3 * f * f * f + c1 * f * f;
}
float ServoEasing::easeInOutBack(float t) {
    const float c1 = 1.70158f;
    const float c2 = c1 * 1.525f;
    return (t < 0.5f)
        ? (pow(2.0f * t, 2.0f) * ((c2 + 1.0f) * 2.0f * t - c2)) / 2.0f
        : (pow(2.0f * t - 2.0f, 2.0f) * ((c2 + 1.0f) * (2.0f * t - 2.0f) + c2) + 2.0f) / 2.0f;
}

// ── Bounce ──────────────────────────────────
float ServoEasing::easeOutBounce(float t) {
    const float n1 = 7.5625f;
    const float d1 = 2.75f;
    if (t < 1.0f / d1) {
        return n1 * t * t;
    } else if (t < 2.0f / d1) {
        t -= 1.5f / d1;
        return n1 * t * t + 0.75f;
    } else if (t < 2.5f / d1) {
        t -= 2.25f / d1;
        return n1 * t * t + 0.9375f;
    } else {
        t -= 2.625f / d1;
        return n1 * t * t + 0.984375f;
    }
}
float ServoEasing::easeInBounce(float t) {
    return 1.0f - easeOutBounce(1.0f - t);
}
float ServoEasing::easeInOutBounce(float t) {
    return (t < 0.5f)
        ? (1.0f - easeOutBounce(1.0f - 2.0f * t)) / 2.0f
        : (1.0f + easeOutBounce(2.0f * t - 1.0f)) / 2.0f;
}
