// -------------------------------------------------------------------------------------------------
// Pin map for the built-in SWS on JTW Manticore
#pragma once

#if !defined(CONFIG_IDF_TARGET_ESP32)
  #error "PINMAP MANTICORE requires the Manticore ESP32."
#endif

#if AXIS1_ENCODER != OFF || AXIS2_ENCODER != OFF
  #error "PINMAP MANTICORE does not support SWS encoders; set AXIS1_ENCODER and AXIS2_ENCODER to OFF."
#endif

// GPIO33 must be open or pulled low on the SWS MCU.
#define PIN_INIT() { \
  pinMode(33, INPUT_PULLDOWN); \
  delay(100); \
  if (digitalRead(33) != LOW) { \
    SERIAL_DEBUG.begin(SERIAL_DEBUG_BAUD); \
    do { \
      SERIAL_DEBUG.println("ERR: SWS firmware detected OnStepX MCU; you must upload the OnStepX firmware here!"); \
      delay(2000); \
    } while (true); \
  } \
  pinMode(33, INPUT); \
}

// Manticore connects OnStepX to the swapped serial port only.
#ifdef SERIAL_SWAP
  #undef SERIAL_SWAP
#endif
#define SERIAL_SWAP ON

// Serial pins match the ESP32 SWS main and swapped port assignments.
#ifndef SERIAL_ONSTEP
  #define SERIAL_ONSTEP Serial1
#endif
#ifndef SERIAL_RX
  #define SERIAL_RX 1
#endif
#ifndef SERIAL_TX
  #define SERIAL_TX 3
#endif
#ifndef SERIAL_SWAPPED_RX
  #define SERIAL_SWAPPED_RX 23
#endif
#ifndef SERIAL_SWAPPED_TX
  #define SERIAL_SWAPPED_TX 5
#endif

#ifndef LED_STATUS_PIN
  #define LED_STATUS_PIN 2
#endif

#define BOOT0_PIN 5
#define ETHERNET_CS_PIN 27
#define ETHERNET_RESET_PIN 26

#define VGPIO_PIN_0 18
#define VGPIO_PIN_1 19
#define VGPIO_PIN_2 22
#define VGPIO_PIN_3 21
#define VGPIO_PIN_4 17
#define VGPIO_PIN_5 25
#define VGPIO_PIN_6 33
#define VGPIO_PIN_7 32
