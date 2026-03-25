/*
  BasicEasing.ino
  ───────────────
  Demonstrates the blocking easeTo() function.
  The servo sweeps from 0° → 180° using every available easing type,
  then returns to 0° with a simple linear move.

  Wiring:
    Signal  → Pin 9
    VCC     → 5 V
    GND     → GND
*/

#include <ServoEasing.h>

ServoEasing myServo;

// List of easing types to demo, paired with a label
struct EaseDemo {
    uint8_t type;
    const char* name;
};

static const EaseDemo demos[] = {
    { EASE_LINEAR,         "Linear"         },
    { EASE_QUAD_IN,        "Quad In"        },
    { EASE_QUAD_OUT,       "Quad Out"       },
    { EASE_QUAD_IN_OUT,    "Quad InOut"     },
    { EASE_CUBIC_IN_OUT,   "Cubic InOut"    },
    { EASE_QUART_IN_OUT,   "Quart InOut"    },
    { EASE_QUINT_IN_OUT,   "Quint InOut"    },
    { EASE_SINE_IN_OUT,    "Sine InOut"     },
    { EASE_EXPO_IN_OUT,    "Expo InOut"     },
    { EASE_CIRC_IN_OUT,    "Circ InOut"     },
    { EASE_ELASTIC_OUT,    "Elastic Out"    },
    { EASE_BACK_OUT,       "Back Out"       },
    { EASE_BOUNCE_OUT,     "Bounce Out"     },
};

static const uint8_t NUM_DEMOS = sizeof(demos) / sizeof(demos[0]);

void setup() {
    Serial.begin(9600);
    myServo.attach(9);
    myServo.write(0);   // Start at 0°
    delay(1000);
}

void loop() {
    for (uint8_t i = 0; i < NUM_DEMOS; i++) {
        Serial.print("Easing: ");
        Serial.println(demos[i].name);

        // Move 0° → 180° with the selected easing over 1 second
        myServo.easeTo(180, 1000, demos[i].type);
        delay(400);

        // Return 180° → 0° linearly
        myServo.easeTo(0, 600, EASE_LINEAR);
        delay(400);
    }
}
