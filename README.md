# SPECTRA-8

SPECTRA-8 is an Arduino library for reading an eight-channel analog reflective IR sensor array through two ADS1115 ADCs. It provides sensor readings, calibration, black/white classification, line-position estimates, and basic sensor diagnostics.

This project is an **unreleased development candidate**. It has not yet been verified on the documented physical hardware. Please treat the hardware and compatibility notes below as the current reference configuration, not as a guarantee for every board or sensor array.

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

## Install

1. Download this repository as a ZIP using GitHub's **Code → Download ZIP** button.
2. In Arduino IDE, choose **Sketch → Include Library → Add .ZIP Library...** and select the downloaded ZIP. Do not extract it first.
3. Install **Adafruit ADS1X15** from Library Manager, along with **Adafruit BusIO** if prompted.
4. Restart Arduino IDE and open an example from **File → Examples → SPECTRA-8**.

The repository root is the library root: the downloaded ZIP must contain a single top-level project folder with `library.properties`, `src/`, and `examples/` directly inside it. If making a ZIP manually, zip the project folder itself; do not zip an extra parent folder around it.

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

For calibrated readings, first call `calibrate()` while moving every sensor over both the black line and white background. Then use `read()` and `normalize()` before calling `classify()` or `calculatePosition()`. See [Calibration and Position](docs/CALIBRATION_AND_POSITION.md) for the full sequence and interpretation.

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
- [MIT License](LICENSE)

## Project status

The project metadata identifies version `0.2.0` as an unreleased development candidate. The library source compiles with strict warnings against the repository's mock interfaces, all six example sketches pass mock-based syntax checks, and the host unit tests pass. These checks do not replace a build with the real Arduino core and Adafruit libraries, which has not yet been verified here. Physical hardware also remains unverified.

Please report reproducible issues with the board and core version, Adafruit ADS1X15 and BusIO versions, wiring, sketch used, and full compiler or runtime output. See [Testing and Compatibility](docs/TESTING.md) for the validation status and release checks.

## License and repository status

SPECTRA-8 is licensed under the [MIT License](LICENSE).
