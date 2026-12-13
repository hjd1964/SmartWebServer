// -------------------------------------------------------------------------------------------------
// Pin map for WIZnet W5500-EVB-Pico (Arduino-Pico core)
// https://docs.wiznet.io/Product/Chip/Ethernet/W5500/w5500-evb-pico
#pragma once

#ifndef SERIAL_ONSTEP
  #define SERIAL_ONSTEP Serial1 // UART0: GPIO0 TX, GPIO1 RX
#endif

#ifndef LED_STATUS_PIN
  #define LED_STATUS_PIN 25
#endif

// The board variant supplies SPI0: MISO 16, SCK 18, MOSI 19.
// GPIO16 through GPIO21 are reserved for the onboard W5500 (INT is GPIO21).
#ifndef ETHERNET_CS_PIN
  #define ETHERNET_CS_PIN 17
#endif
#ifndef ETHERNET_RESET_PIN
  #define ETHERNET_RESET_PIN 20
#endif
