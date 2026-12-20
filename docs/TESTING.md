
# SPECTRA-8 Testing Guide

This document describes the testing process for the SPECTRA-8 Arduino library.

## Testing Objectives

- Verify library initialization.
- Verify dual ADS1115 communication.
- Verify all eight sensor channels.
- Verify raw ADC readings.
- Verify voltage conversion.
- Verify calibration.
- Verify normalization.
- Verify black and white classification.
- Verify line position calculation.
- Verify sensor diagnostics.

## Software Compatibility Targets

The intended development targets are:

- Arduino IDE 1.8.x.
- Arduino IDE 2.x.
- Arduino CLI.

These are compatibility targets and should not be considered fully verified until tested.

## Board Compatibility Targets

Local compile matrix completed on 2026-12-20 using Arduino CLI 1.6.1, Arduino AVR Boards 1.8.8, Adafruit ADS1X15 2.6.2, and Adafruit BusIO 1.17.4.

| Board | FQBN | Examples | Result |
|---|---|---:|---|
| Arduino Uno | `arduino:avr:uno` | 6 of 6 | Passed locally |
| Arduino Nano | `arduino:avr:nano` | 6 of 6 | Passed locally |
| Arduino Pro Mini | `arduino:avr:pro` | 6 of 6 | Passed locally |
| LilyPad Arduino | `arduino:avr:lilypad` | 6 of 6 | Passed locally |

## Example Compilation

Compile each example separately:

- Automatic_Sensors_Calibration
- Basic_SensorReading
- Black_White_LineDetection
- CustomConfiguration
- LinePosition
- Sensor_Diagnostics

## Hardware Testing Checklist

- [ ] Arduino initializes successfully.
- [ ] ADS1115 at 0x48 is detected.
- [ ] ADS1115 at 0x49 is detected.
- [ ] All eight sensor channels return readings.
- [ ] Raw ADC values are reasonable.
- [ ] Voltage readings are correct.
- [ ] Calibration completes successfully.
- [ ] Black surface is detected correctly.
- [ ] White surface is detected correctly.
- [ ] Line position is calculated correctly.
- [ ] Sensor diagnostics are correct.

## Test Results

| Test | Result | Evidence / limitation |
|---|---|---|
| Host unit tests | Passed locally | Build and run using the command below |
| Library source and all six examples syntax-checked against repository mocks | Passed locally | `g++ -std=c++11 -Wall -Wextra -Werror`; this does not replace a build with the Arduino core and Adafruit libraries |
| Arduino board/example builds | Passed locally | All 24 combinations in the matrix above compiled |
| GitHub Actions run | Not checked | The workflow is configured, but this local-only review did not push changes or inspect remote runs |
| Physical sensor hardware | Pending | No hardware test results are recorded |

Do not mark a test as passed without performing it.

Run the host unit tests from the repository root with:

```sh
g++ -std=c++11 -Wall -Wextra -Werror \
  -Itest/mocks -Isrc \
  test/test_SPECTRA_8.cpp \
  test/mocks/mocks_arduino_runtime.cpp \
  src/SPECTRA_8.cpp \
  -o /tmp/spectra8-host-tests
/tmp/spectra8-host-tests
```

The host tests cover default configuration and channel mapping, invalid configurations, ADC initialization failure, transactional read failure, calibration, polarity, classification, position, thresholds, and bounds-safe getters.

## Current Verification Status

Hardware verification and compatibility testing must be recorded as completed only after actual testing.
