# Module 1.4

## Homework 1

ESP32-S3 DevKitC-1, Arduino framework.

- The LED on GPIO 15 blinks. The pin works in `OUTPUT_OPEN_DRAIN` mode, so `LOW` turns the LED on.
- The external button (GPIO 16) cycles the blink period: 100, 250, 500 (default), 1000, 2000 ms.
- The internal `BOOT` button (GPIO 0) cycles the onboard RGB LED (GPIO 48) colour: green, red, blue.

<img src="preview.png" alt="Wiring in Wokwi" width="640">

<img src="photo.jpeg" alt="Breadboard photo" width="640">
