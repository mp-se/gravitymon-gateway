#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>

// Waveshare ESP32-S3-LCD-1.54 (no touch). No GPIO enabled LED on this board,
// TX is used to avoid conflicts since the LED is not used.
static const uint8_t LED_BUILTIN = 43;
#define BUILTIN_LED  LED_BUILTIN // backward compatibility
#define LED_BUILTIN LED_BUILTIN  // allow testing #ifdef LED_BUILTIN

static const uint8_t TX = 43;
static const uint8_t RX = 44;

// I2C bus: ES8311/ES7210 audio codecs, QMI8658 IMU, PCF85063 RTC
static const uint8_t SCL = 41;
static const uint8_t SDA = 42;

// The LCD owns SPI (SCK 38, MOSI 39, CS 21); nothing else is wired to it.
static const uint8_t SS = 21;
static const uint8_t MOSI = 39;
static const uint8_t MISO = 40;  // not connected, kept for the core
static const uint8_t SCK = 38;

static const uint8_t A0 = 1;
static const uint8_t A1 = 2;
static const uint8_t A2 = 3;
static const uint8_t A3 = 4;
static const uint8_t A4 = 5;
static const uint8_t A5 = 6;
static const uint8_t A6 = 7;
static const uint8_t A7 = 8;
static const uint8_t A8 = 9;
static const uint8_t A9 = 10;
static const uint8_t A10 = 11;
static const uint8_t A11 = 12;
static const uint8_t A12 = 13;
static const uint8_t A13 = 14;
static const uint8_t A14 = 15;
static const uint8_t A15 = 16;
static const uint8_t A16 = 17;
static const uint8_t A17 = 18;
static const uint8_t A18 = 19;
static const uint8_t A19 = 20;

static const uint8_t T1 = 1;
static const uint8_t T2 = 2;
static const uint8_t T3 = 3;
static const uint8_t T4 = 4;
static const uint8_t T5 = 5;
static const uint8_t T6 = 6;
static const uint8_t T7 = 7;
static const uint8_t T8 = 8;
static const uint8_t T9 = 9;
static const uint8_t T10 = 10;
static const uint8_t T11 = 11;
static const uint8_t T12 = 12;
static const uint8_t T13 = 13;
static const uint8_t T14 = 14;

#endif /* Pins_Arduino_h */
