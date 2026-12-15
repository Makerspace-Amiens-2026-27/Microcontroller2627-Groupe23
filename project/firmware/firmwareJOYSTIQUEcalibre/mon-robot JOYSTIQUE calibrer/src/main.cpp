#include "config.h"

constexpr int JOYSTICK_DEADZONE = 300;
int joystickCenterX = 2048;
int joystickCenterY = 2048;

void calibrateJoystick() {
    long sumX = 0;
    long sumY = 0;
    for (int i = 0; i < 16; i++) {
        sumX += analogRead(PIN_JOYSTICK_X);
        sumY += analogRead(PIN_JOYSTICK_Y);
        delay(2);
    }
    joystickCenterX = sumX / 16;
    joystickCenterY = sumY / 16;
}

// Convertit une lecture brute (0..4095) en valeur entre -1.0 et +1.0
float normalizeJoystick(int raw, int center) {
    int offset = raw - center;
    if (abs(offset) < JOYSTICK_DEADZONE) {
        return 0.0f;
    }
    int range = (offset > 0) ? (4095 - center) : center;
    return constrain((float)offset / range, -1.0f, 1.0f);
}

void setup() {
    Serial.begin(115200);
    pinMode(PIN_JOYSTICK_SELECT, INPUT_PULLUP);
    analogReadResolution(12);  // lectures entre 0 et 4095
    calibrateJoystick();
}

void loop() {
    float x = normalizeJoystick(analogRead(PIN_JOYSTICK_X), joystickCenterX);
    float y = normalizeJoystick(analogRead(PIN_JOYSTICK_Y), joystickCenterY);
    bool pressed = digitalRead(PIN_JOYSTICK_SELECT) == LOW;

    Serial.printf("x=%.2f y=%.2f select=%d\n", x, y, pressed);
    delay(100);
}