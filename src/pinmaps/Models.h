// -------------------------------------------------------------------------------------------------
// Loads pinmap model for current configuration
#pragma once

#if PINMAP == AUTO
  #if defined(CONFIG_IDF_TARGET_ESP32S2)
    #include "auto/Pins.Esp32s2.h"
    #define PINMAP_STR "ESP32-S2"
  #elif defined(CONFIG_IDF_TARGET_ESP32C3)
    #include "auto/Pins.Esp32c3.h"
    #define PINMAP_STR "ESP32-C3"
  #elif defined(ESP32)
    #include "auto/Pins.Esp32.h"
    #define PINMAP_STR "ESP32"
  #elif defined(ESP8266)
    #include "auto/Pins.Esp8266.h"
    #define PINMAP_STR "ESP8266"
  #elif defined(__M0__)
    #include "auto/Pins.M0.h"
    #define PINMAP_STR "ARDUINO M0"
  #elif defined(__TEENSYDUINO__)
    #include "auto/Pins.Teensy.h"
    #define PINMAP_STR "TEENSY"
  #elif defined(ARDUINO_WIZNET_5500_EVB_PICO)
    #include "auto/Pins.W5500Pico.h"
    #define PINMAP_STR "W5500-EVB-Pico"
  #endif
#elif PINMAP == MANTICORE
  #include "Pins.Manticore.h"
  #define PINMAP_STR "JTW MANTICORE v1.0"
#elif PINMAP == SAL_XB1
  #include "Pins.SAL_XB1.h"
  #define PINMAP_STR "SAL-XB1"
#else
  #error "Unknown SWS PINMAP selection."
#endif

// all unassigned pins OFF
#include "Pins.defaults.h"

#if LED_STATUS_ON_STATE == HIGH
  #define LED_STATUS_OFF_STATE LOW
#else
  #define LED_STATUS_OFF_STATE HIGH
#endif
