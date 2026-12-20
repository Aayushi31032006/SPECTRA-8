# SPECTRA-8

Welcome to SPECTRA-8. This Arduino library reads an eight-channel analog reflective IR sensor array through two ADS1115 ADCs. It gives you the raw readings and tools to calibrate the sensors, distinguish black from white, and estimate where a line sits under the array.

The goal is to make the sensor easier to understand and use in your own Arduino projects. The examples start with raw readings and build toward calibration and line position. Motor control and robot behavior stay in your sketch, so you can keep building your project your way.

This project is still in development and has not yet been verified on the documented physical hardware. The setup below is a reference configuration, not a promise that every board or sensor array will behave the same way.

## What it does

- Reads eight analog sensor channels using two ADS1115 ADCs.
- Calibrates each channel against its observed minimum and maximum readings.
- Normalizes readings and classifies sensors as black or white.
- Estimates line position and signed error across the sensor array.
- Includes six sketches for basic readings, calibration, detection, position, diagnostics, and custom configuration.

Motor control, PID, and maze-solving are intentionally outside this library's scope.

## Hardware reference

The default configuration expects an Arduino Nano, two ADS1115 modules, and an eight-channel analog reflective IR sensor array.

| Setting | Default |
|---|---|
| ADC 1 address (S1–S4) | `0x48` |
| ADC 2 address (S5–S8) | `0x49` |
| ADS1115 gain | `GAIN_ONE` (±4.096 V full-scale range) |
| Sensor order | S1 is leftmost; S8 is rightmost |
| ADC channel map | AIN3, AIN2, AIN1, AIN0 on each ADC |
| Black polarity | Black produces a higher ADC reading |
| Nano I2C pins | SDA = A4; SCL = A5 |

These are software defaults. Check your board's wiring, sensor polarity, and ADC supply voltage before use.

> **Electrical safety:** An ADS1115 input must stay between ground and the device's supply voltage. `GAIN_ONE` does not make a 5 V signal safe when the ADC is powered at 3.3 V. Check the breakout board's specifications before connecting sensor outputs.

## Getting started

You will need an Arduino board with I2C, two ADS1115 modules, an eight-channel analog reflective IR sensor array, and the **Adafruit ADS1X15** library. Install Adafruit ADS1X15 from Library Manager; install **Adafruit BusIO** too if Arduino IDE prompts you.

To install SPECTRA-8 manually:

1. Download and extract this repository.
2. Copy the folder containing `library.properties`, `src/`, and `examples/` into your Arduino sketchbook's `libraries` folder.
3. Restart Arduino IDE.
4. Open **File → Examples → SPECTRA-8**.

For board setup, dependency details, and a recommended first-run sequence, see [Installation](docs/INSTALLATION.md) and [Hardware Setup](docs/HARDWARE_SETUP.md).

## Quick start

```cpp
#include <SPECTRA_8.h>

SPECTRA8 sensors;

void setup() {
  Serial.begin(115200);

  if (!sensors.begin()) {
    Serial.println(F("Could not initialize both ADS1115 devices."));
    while (true) {
      delay(100);
    }
  }
}

void loop() {
  if (sensors.read()) {
    for (uint8_t i = 0; i < 8; ++i) {
      Serial.print(F("S"));
      Serial.print(i + 1);
      Serial.print(F(": "));
      Serial.println(sensors.getRaw(i));
    }
  } else {
    Serial.println(F("Sensor read failed."));
  }

  delay(250);
}
```

This quick start prints raw ADC readings so you can check that the hardware is connected. To use calibrated readings, first call `calibrate()` while moving every sensor over both the black line and white background. Then use `read()` and `normalize()` before calling `classify()` or `calculatePosition()`. The [Calibration and Position guide](docs/CALIBRATION_AND_POSITION.md) walks through the full sequence and explains the results.

## Examples

| Sketch | What it demonstrates |
|---|---|
| [Basic Sensor Reading](examples/Basic_SensorReading/Basic_SensorReading.ino) | Raw ADC counts and calculated voltage |
| [Automatic Sensors Calibration](examples/Automatic_Sensors_Calibration/Automatic_Sensors_Calibration.ino) | Per-channel calibration and normalized values |
| [Black/White Line Detection](examples/Black_White_LineDetection/Black_White_LineDetection.ino) | Sensor classification and line detection |
| [Line Position](examples/LinePosition/LinePosition.ino) | Weighted position and signed error |
| [Sensor Diagnostics](examples/Sensor_Diagnostics/Sensor_Diagnostics.ino) | Per-channel and array diagnostics |
| [Custom Configuration](examples/CustomConfiguration/CustomConfiguration.ino) | Custom addresses, gain, channel map, and thresholds |

The [Examples Guide](docs/EXAMPLES.md) describes the recommended order and prerequisites.

## Position and error

Position is a weighted coordinate from `0` (S1, left) to `65535` (S8, right), with the center near `32768`. The signed error is calculated as `32768 - position`: positive means the line is left of center, and negative means it is right of center. Check `isPositionValid()` before using the result.

## Documentation

- [Installation](docs/INSTALLATION.md)
- [Hardware Setup](docs/HARDWARE_SETUP.md)
- [Examples Guide](docs/EXAMPLES.md)
- [Calibration and Position](docs/CALIBRATION_AND_POSITION.md)
- [API Reference](docs/API_REFERENCE.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)
- [Testing and Compatibility](docs/TESTING.md)
- [Contributing](docs/CONTRIBUTING.md)
- [Changelog](CHANGELOG.md)
- License status: see [License and repository status](#license-and-repository-status).

## Project status

This is development version `0.1.0`, not a hardware-verified release. Host unit tests and strict syntax checks against local Arduino/ADS1115 mocks pass. All six examples also compiled locally with Arduino CLI 1.6.1, Arduino AVR Boards 1.8.8, Adafruit ADS1X15 2.6.2, and Adafruit BusIO 1.17.4 for Uno, Nano, Pro Mini, and LilyPad (24 builds total). This verifies compilation only; physical sensor hardware has not been tested. GitHub Actions is configured for the same compile matrix and host tests, but its remote run status has not been checked during this local-only review.

Please report reproducible issues with the board and core version, Adafruit ADS1X15 and BusIO versions, wiring, sketch used, and full compiler or runtime output. See [Testing and Compatibility](docs/TESTING.md) for the validation status and release checks.

## License and repository status

SPECTRA-8 is distributed under the [MIT License](LICENSE). The license names the project contributors as copyright holders. The repository URL in `library.properties` points to this project's GitHub repository.
