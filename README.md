# ServoEasing — Arduino Library

Smooth servo movement with **30+ easing functions**. Drop-in companion to the built-in `Servo` library.

---

## Installation

1. Download / clone this repository.  
2. Copy the `ServoEasing` folder into your Arduino `libraries` folder  
   (e.g. `~/Documents/Arduino/libraries/ServoEasing`).  
3. Restart the Arduino IDE.  
4. `#include <ServoEasing.h>` in your sketch.

---

## Quick Start

```cpp
#include <ServoEasing.h>

ServoEasing myServo;

void setup() {
    myServo.attach(9);      // servo on pin 9
    myServo.write(0);       // start at 0°
    delay(500);
}

void loop() {
    // Move to 180° in 1 second with a bounce finish
    myServo.easeTo(180, 1000, EASE_BOUNCE_OUT);
    delay(500);

    // Return to 0° in 800 ms with an elastic finish
    myServo.easeTo(0, 800, EASE_ELASTIC_OUT);
    delay(500);
}
```

---

## API Reference

### Setup
| Method | Description |
|--------|-------------|
| `attach(pin)` | Attach servo to a digital pin |
| `attach(pin, minPulse, maxPulse)` | Attach with custom pulse widths (µs) |
| `detach()` | Release the servo |
| `write(angle)` | Immediately set position (no easing) |
| `read()` | Returns the last written angle |

### Blocking Movement
| Method | Description |
|--------|-------------|
| `easeTo(angle, durationMs, easingType)` | Move and **block** until done |

### Non-Blocking Movement
| Method | Description |
|--------|-------------|
| `startEaseTo(angle, durationMs, easingType)` | Start move (returns immediately) |
| `update()` | Call in `loop()` — returns `true` while moving |
| `isMoving()` | Returns `true` if a move is in progress |

### Static Easing Math
All easing functions are also available as `static` methods. They accept and return a `float` in `[0.0, 1.0]`:

```cpp
float pos = ServoEasing::easeOutBounce(0.75f);  // → 0.972...
```

---

## Easing Types

| Constant | Curve |
|----------|-------|
| `EASE_LINEAR` | Constant speed |
| `EASE_QUAD_IN / OUT / IN_OUT` | Quadratic |
| `EASE_CUBIC_IN / OUT / IN_OUT` | Cubic |
| `EASE_QUART_IN / OUT / IN_OUT` | Quartic |
| `EASE_QUINT_IN / OUT / IN_OUT` | Quintic |
| `EASE_SINE_IN / OUT / IN_OUT` | Sinusoidal |
| `EASE_EXPO_IN / OUT / IN_OUT` | Exponential |
| `EASE_CIRC_IN / OUT / IN_OUT` | Circular |
| `EASE_ELASTIC_IN / OUT / IN_OUT` | Elastic (springy overshoot) |
| `EASE_BACK_IN / OUT / IN_OUT` | Back (slight overshoot) |
| `EASE_BOUNCE_IN / OUT / IN_OUT` | Bounce |

> Visualise every curve at **https://easings.net**

---

## Examples

| Sketch | What it shows |
|--------|---------------|
| `BasicEasing` | Sweeps through all easing types, blocking mode |
| `NonBlocking` | Moves a servo while blinking an LED simultaneously |
| `MultiServo` | Two servos with different easings running at the same time |

---

## Tuning Speed Resolution

`SERVO_EASING_DEFAULT_STEP_MS` (default **20 ms**) controls the blocking loop's step interval. Lower values → smoother motion but more CPU. You can override it before including the header:

```cpp
#define SERVO_EASING_DEFAULT_STEP_MS 10
#include <ServoEasing.h>
```

For non-blocking mode, resolution is determined by how often you call `update()`.

---

## Compatibility

Tested on: **Arduino Uno, Nano, Mega, ESP32, ESP8266, Arduino Zero (SAMD)**  
Requires the standard `Servo` library (bundled with the Arduino IDE).
