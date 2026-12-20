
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

| Board | FQBN | Status |
|---|---|---|
| Arduino Uno | arduino:avr:uno | Pending |
| Arduino Nano | arduino:avr:nano | Pending |
| Arduino Pro Mini | arduino:avr:pro | Pending |
| LilyPad Arduino | arduino:avr:lilypad | Pending |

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
| Library source and all six examples syntax-checked against repository mocks | Passed locally | `g++ -std=c++11 -Wall -Wextra -Werror`; this does not replace a build with the Arduino core and Adafruit libraries |
| Host unit tests | Not run | `test/test_SPECTRA_8.cpp` is empty in this checkout |
| Arduino board/example builds | Pending | The GitHub Actions workflow is configured; check its run results |
| Physical sensor hardware | Pending | No hardware test results are recorded |

Do not mark a test as passed without performing it.

## Current Verification Status

Hardware verification and compatibility testing must be recorded as completed only after actual testing.
