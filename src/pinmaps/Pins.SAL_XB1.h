// -------------------------------------------------------------------------------------------------
// Pin map for the ESP8266 SWS on SAL-XB1
#pragma once

#if !defined(ESP8266)
  #error "PINMAP SAL_XB1 requires an ESP8266 SWS."
#endif

#if AXIS1_ENCODER != OFF || AXIS2_ENCODER != OFF
  #error "PINMAP SAL_XB1 does not support SWS encoders; set AXIS1_ENCODER and AXIS2_ENCODER to OFF."
#endif

// SAL-XB1 connects OnStepX to the swapped serial port only.
#ifdef SERIAL_SWAP
  #undef SERIAL_SWAP
#endif
#define SERIAL_SWAP ON

// Standard WeMos D1 Mini serial port
#ifndef SERIAL_ONSTEP
  #define SERIAL_ONSTEP Serial
#endif

#ifndef LED_STATUS_PIN
  #define LED_STATUS_PIN     2   // pin GPIO2 is the status led
#endif

#define BOOT0_PIN            15  // pin D8, GPIO15 to Boot0 of STM32 etc. (no swapped serial if active)

#define ETHERNET_RESET_PIN   D2  // pin# for controlling the reset of W5500 so it comes up properly
#define ETHERNET_CS_PIN      D1  // pin# for W5500 SPI CS
#define SD_CARD_CS_PIN       OFF // pin 4 to CS for SD adapter on Arduino Ethernet Shield

// Generic ESP8266 SWS virtual GPIO assignments.
#define VGPIO_PIN_0          14
#define VGPIO_PIN_1          12
#define VGPIO_PIN_2          5
#define VGPIO_PIN_3          4
