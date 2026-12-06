#ifndef LEDC_SERVO_H
#define LEDC_SERVO_H

#include <Arduino.h>
#include <esp_arduino_version.h>

// Direct-drive servo driver for classic ESP32 (ESP32-WROOM-32).
// One LEDC hardware PWM channel per servo, 50 Hz, 12-bit resolution.
// Drop-in replacement for the PCA9685 driver used in the ESP32-S3 build:
// same method names, same angle -> pulse mapping (150..600 counts, i.e.
// ~0.73..2.93 ms), so saved calibration values carry over unchanged.
//
// Works on Arduino-ESP32 core 2.0.x AND 3.x: core 3.x removed
// ledcSetup()/ledcAttachPin() and made ledcWrite() take a pin instead of
// a channel, so the 3.x path is selected with ESP_ARDUINO_VERSION_MAJOR.
// Wiring: one GPIO per servo (see SERVO_PIN[] in EyeMech.ino). Servos still
// need their own 5-6 V supply with a common ground to the ESP32 — the
// board's 3.3 V / 5 V pins cannot drive 6 servos.

#ifndef ESP_ARDUINO_VERSION_MAJOR
#define ESP_ARDUINO_VERSION_MAJOR 2
#endif

#define LEDC_SERVO_FREQ_HZ  50
#define LEDC_SERVO_BITS     12
#define LEDC_SERVO_MIN      150   // counts for 0 degrees
#define LEDC_SERVO_MAX      600   // counts for 180 degrees
#define LEDC_SERVO_COUNT    6

class LedcServo {
public:
    LedcServo();
    void begin(const uint8_t pins[LEDC_SERVO_COUNT]);  // attach pins, 50 Hz, 12-bit
    void setPWMFreq(float freq_hz);                    // re-applies freq to all channels
    void setPWM(uint8_t channel, uint16_t on, uint16_t off);  // 'on' ignored: LEDC has no phase offset
    void setServoAngle(uint8_t channel, int angle);
    bool isConnected();    // always true: no I2C device to ping
    void setDebug(bool enable);
private:
    float _freq = LEDC_SERVO_FREQ_HZ;
    bool _debug = false;
    uint8_t _pins[LEDC_SERVO_COUNT] = {0};  // pin per channel; core 3.x ledcWrite() takes a pin
};

#endif
