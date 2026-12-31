# OnStep Smart Web Server
This is the WiFi and Ethernet web server for OnStep, it is also sometimes referred to as the "SWS".
The SWS enables OnStep to be controlled from a website and/or by passing commands over IP.
The SWS is known to work from personal computers (using a web browser, ASCOM, or INDI), phones (Android and iOS), tablets, and the wireless Smart Hand Controller.

# Optionally, the SWS can also provide:
Support for encoders where it integrates tightly with OnStep; or if not using Encoders, OnStepX can use those four connections (pins) as general purpose I/O.
There is also support for using the "ACGAM R1 Bluetooth 4.0 Wireless Gamepad" over Bluetooth LE which you can read about here:
https://onstep.groups.io/g/main/wiki/26762

# Flashing The Smart Web Server
The exact flashing procedure depends on which device you will be using.  You can find instructions for setting up the SWS in its Wiki here:
https://onstep.groups.io/g/main/wiki/26881

For the WIZnet W5500-EVB-Pico, select **WIZnet W5500-EVB-Pico** from Earle Philhower's
Arduino-Pico board package and set `OPERATIONAL_MODE` to `ETHERNET_W5500` in `Config.h`.
Install the Ethernet library and, when `MDNS_SERVER` is enabled, ArduinoMDNS.
The RP2040 HAL uses the core's flash EEPROM emulation for settings; no external EEPROM is needed.

The board pinmap uses UART0 (`Serial1`, GPIO0 TX and GPIO1 RX) for OnStep, GPIO25 for
the active-high status LED, and the onboard W5500 on SPI0 (MISO 16, CS 17, SCK 18,
MOSI 19, reset 20). GPIO16 through GPIO21 are reserved for Ethernet. Optional
encoder, virtual GPIO, and OnStep BOOT0 connections have no assigned pins by default;
define those pins in `Config.h` when using them. Ethernet can start with the cable
unplugged and obtain its DHCP address after the cable is connected.

# Runtime axis configuration
The default editor targets current OnStepX. For OnStep 4.24, set
`DISPLAY_LEGACY_CONFIG` to `ON` in `Extended.config.h` and rebuild SWS. Enable
Advanced Configuration on the controller page and reboot OnStep before editing.
OnStep 4.24 mount type is set when building OnStep; the steps-per-worm-rotation
control is on the mount page under PEC settings.
# License
The Smart Web Server is open source free software, licensed under the GPL.

See [LICENSE.txt](./LICENSE.txt) file.

# Primary Author
[Howard Dutton](http://www.stellarjourney.com)
