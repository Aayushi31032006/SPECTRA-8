# Installation

## Status

This document describes the current SPECTRA-8 Arduino library source tree. Version `0.2.0` is an unreleased development candidate. It must not be described as hardware-verified or universally compatible until the validation plan in [TESTING.md](TESTING.md) has been completed and recorded.

## Requirements

- Arduino IDE 2.x (or a compatible Arduino build environment).
- An Arduino board with I2C support. The initial target is Arduino Nano (ATmega328P).
- Two ADS1115 16-bit I2C ADC modules.
- The SPECTRA-8 eight-channel analog reflective sensor array.
- The **Adafruit ADS1X15** library and its required **Adafruit BusIO** dependency.

The library currently includes `Adafruit_ADS1X15.h`. It does not use the separate `ADS1115-master` archive.

## Install using Arduino IDE

1. Download and extract the SPECTRA-8 repository/archive.
2. Confirm that the extracted library folder contains `library.properties`, `src/`, `examples/`, and `README.md` directly inside it.
3. Copy the complete `SPECTRA-8` folder into the sketchbook `libraries` directory. Typical locations are:
   - Windows: `Documents/Arduino/libraries/`
   - macOS: `~/Documents/Arduino/libraries/`
   - Linux: `~/Arduino/libraries/`
4. In Arduino IDE, open **Tools → Manage Libraries**.
5. Search for and install **Adafruit ADS1X15**. Install **Adafruit BusIO** if the Library Manager does not install it automatically.
6. Restart Arduino IDE.
7. Open **File → Examples → SPECTRA-8 → Basic_SensorReading**.
8. Select the correct board, processor/bootloader option, and port. For a classic Nano clone, the processor may need to be set to **ATmega328P (Old Bootloader)**.
9. Compile before uploading.

## First test sequence

1. Run `Basic_SensorReading` to verify that both ADCs initialize and raw values can be read.
2. Run an I2C scanner if `begin()` returns false. The default addresses are `0x48` and `0x49`.
3. Run `Automatic_Sensors_Calibration` with every sensor moved across both the black and white calibration surfaces during the calibration interval.
4. Run `Black_White_LineDetection` and inspect each channel's classification.
5. Run `LinePosition` only after calibration and polarity have been confirmed.

Do not proceed to position-based robot control if the sensor readings, calibration, or polarity are not correct.

## Build troubleshooting

- `Adafruit_ADS1X15.h: No such file`: install Adafruit ADS1X15.
- `Adafruit_I2CDevice.h: No such file`: install/update Adafruit BusIO.
- `Adafruit_ADS1X15::begin` signature mismatch: record the installed library version and compiler error; do not randomly edit the library API. Compatibility must be checked against the installed version.
- Example not visible: check that the folder nesting is exactly `libraries/SPECTRA-8/library.properties`, then restart the IDE.

## Reproducibility information

For bug reports, include Arduino IDE version, board/processor selection, operating system, Adafruit ADS1X15 version, Adafruit BusIO version, full compiler output, and the exact example being compiled.
