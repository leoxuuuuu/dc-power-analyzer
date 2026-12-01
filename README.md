# DC power analyzer

This is a small bench meter I built to measure DC voltage, current, power and energy while I test circuits. The prototype is on a breadboard, and I've also designed a two-layer KiCad board for it.

![Breadboard prototype](images/analyzer.jpg)

## Hardware

- Raspberry Pi Pico
- INA226 power monitor at I²C address 0x40, with a 0.1 Ω shunt
- 128×64 SSD1306 OLED at I²C address 0x3C
- The sensor and the screen share one I²C bus: SDA on GP0, SCL on GP1

## What the firmware does

Once a second, the Pico reads the bus voltage, shunt voltage and current from the INA226. It calculates power and adds it to a running energy total. The OLED shows volts, milliamps and milliwatts, and the serial monitor (115200 baud) prints those three plus shunt voltage and energy in mWh. The energy total starts at zero on every power-up.

If the screen or the sensor doesn't respond at startup, the firmware reports which one is missing and stops.

## Calibration

The firmware multiplies the bus voltage by 0.95. I picked that factor by comparing the readings with a multimeter. Because it's a ratio, it corrects a percentage error and not a fixed offset.

## Limits

The breadboard prototype is configured for 0.5 A. The PCB was designed for 0 to 24 V and up to 3 A. Those are design targets for the board, not measured results.

![KiCad 3D view](images/kicad-3d.jpg)

## Building

The sketch is in `firmware/dc_power_analyzer`. It uses the Arduino-Pico core (Earle Philhower), the INA226 library by Rob Tillaart, and Adafruit's SSD1306 and GFX libraries.
