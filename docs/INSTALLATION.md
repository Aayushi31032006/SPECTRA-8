
# SPECTRA-8 Installation Guide

## Requirements

- Arduino IDE 1.8.x or 2.x.
- Arduino AVR Boards platform.
- Adafruit ADS1X15 library.
- Adafruit BusIO dependency.
- Compatible Arduino board.

## Arduino IDE Installation

1. Download this repository as a ZIP.
2. Open Arduino IDE.
3. Select Sketch → Include Library → Add .ZIP Library.
4. Select the ZIP file.
5. Install the Adafruit ADS1X15 library through Library Manager.
6. Restart Arduino IDE.

## Manual Installation

1. Download the repository.
2. Extract the ZIP.
3. Ensure the library folder contains `library.properties`, `src/`, and `examples/`.
4. Copy the library folder to the Arduino libraries directory.
5. Restart Arduino IDE.

## Arduino CLI Installation

Update the board index:

    arduino-cli core update-index

Install AVR boards:

    arduino-cli core install arduino:avr

Install the ADS1115 library:

    arduino-cli lib install "Adafruit ADS1X15"

Compile for Arduino Uno:

    arduino-cli compile --fqbn arduino:avr:uno --library . examples/Basic_SensorReading

Compile for Arduino Nano:

    arduino-cli compile --fqbn arduino:avr:nano --library . examples/Basic_SensorReading

Compile for Arduino Pro Mini:

    arduino-cli compile --fqbn arduino:avr:pro --library . examples/Basic_SensorReading

Compile for LilyPad:

    arduino-cli compile --fqbn arduino:avr:lilypad --library . examples/Basic_SensorReading

## Installation Verification

After installation:

1. Open Arduino IDE.
2. Navigate to File → Examples.
3. Locate **SPECTRA-8**.
4. Open Basic_SensorReading.
5. Select your Arduino board.
6. Compile the example.
7. Upload it after checking your hardware connections.

## Important

Successful compilation does not guarantee that the sensor hardware is working correctly. Verify I2C communication, sensor readings and calibration separately.
