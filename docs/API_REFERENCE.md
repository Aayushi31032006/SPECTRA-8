# API Reference

This reference documents the public declarations currently present in `src/SPECTRA_8.h`. It is not a substitute for compiling against the exact dependency versions used by an application.

## Include and object

```cpp
#include <SPECTRA_8.h>

SPECTRA8 sensors;
```

## Configuration structure

`SPECTRA8Config` contains:

| Field | Type | Meaning |
|---|---|---|
| `adc1Address` | `uint8_t` | I2C address for sensors S1–S4; default `0x48` |
| `adc2Address` | `uint8_t` | I2C address for sensors S5–S8; default `0x49` |
| `gain` | `adsGain_t` | ADS1115 gain setting; default `GAIN_ONE` |
| `channelMap[8]` | `uint8_t[8]` | AIN channel for each sensor; default `{3,2,1,0,3,2,1,0}` |
| `blackIsHigher` | `bool` | `true` if black produces a higher raw reading |
| `blackThreshold` | `uint16_t` | Black-strength threshold, 0–1000; default 600 |
| `minimumCalibrationRange` | `uint16_t` | Minimum raw min-to-max span for each sensor; default 100 |
| `positionMinimumStrength` | `uint16_t` | Minimum strength included in weighted position; default 100 |

## Initialization

```cpp
bool begin(TwoWire *wire = &Wire);
bool begin(const SPECTRA8Config &config, TwoWire *wire = &Wire);
```

Validates and copies the supplied configuration, initializes both ADS1115 devices, and applies the configured gain. Returns `true` only if the configuration is valid and both ADCs initialize. Valid configurations use distinct ADS1115 addresses from `0x48` through `0x4B`, channel numbers 0–3, a supported gain, `blackThreshold` and `positionMinimumStrength` from 0–1000, and a `minimumCalibrationRange` from 1–32767. Starting initialization clears old calibration and derived state. Invalid configurations return `false` without initializing the I2C bus.

Example:

```cpp
if (!sensors.begin()) {
  Serial.println("One or both ADS1115 devices were not detected.");
}
```

## Acquisition and processing

| Method | Return | Description |
|---|---|---|
| `read()` | `bool` | Reads all eight channels sequentially. Returns false if either ADC was not initialized or a returned reading is negative. Raw values are updated only after all eight reads succeed, so a failed read does not partially replace the previous sample. |
| `calibrate(uint32_t durationMs = 10000UL)` | `bool` | Collects per-channel minimum and maximum values during the requested interval. Returns true only if all eight channel ranges meet the configured minimum. This call blocks while calibration runs. |
| `normalize()` | `bool` | Converts current raw readings to per-channel values from 0 to 1000 using calibration extrema, then computes black strength using configured polarity. |
| `classify()` | `void` | Classifies each channel as black or white using `blackThreshold` and updates counts/percentage. Call after a successful `normalize()`. |
| `calculatePosition()` | `void` | Calculates a strength-weighted position from 0 to 65535, six overlapping triplet sums, and signed error. Call after a successful `normalize()`. |

Recommended call order:

```cpp
if (sensors.read() && sensors.normalize()) {
  sensors.classify();
  sensors.calculatePosition();
}
```

Call classification and position processing only after a successful `read()` and `normalize()`. The current implementation does not track whether the latest raw sample has been read or normalized, and it does not return a status from `classify()` or `calculatePosition()`.

## Getters

| Method | Meaning |
|---|---|
| `getRaw(sensor)` | Raw signed ADS1115 reading for sensor index 0–7 |
| `getVoltage(sensor)` | Approximate input voltage calculated from raw count and configured gain |
| `getNormalized(sensor)` | Calibrated value, nominally 0–1000 |
| `getBlackStrength(sensor)` | Polarity-adjusted black strength, nominally 0–1000 |
| `isBlack(sensor)` / `isWhite(sensor)` | Most recently classified state |
| `isLineDetected()` / `isLineLost()` | Current classification summary; line detected means at least one channel is classified black |
| `isCalibrationValid()` | Whether all eight channels passed the most recent calibration |
| `isPositionValid()` | Whether the most recent position calculation had nonzero eligible strength |
| `getPosition()` | Weighted position, 0–65535; center is approximately 32768 |
| `getError()` | `32768 - position`; positive indicates left, negative indicates right |
| `getBlackCount()` / `getWhiteCount()` | Number of classified black/white channels, 0–8 |
| `getLeftCount()` / `getRightCount()` | Black channels among S1–S4 / S5–S8 |
| `getBlackPercent()` | Integer percentage of channels classified black, 0–100 |
| `getChannelHealthPercent()` | Percentage of channels whose calibration range passed the minimum check |
| `getTripletStrength(triplet)` | Sum of black strengths for a three-sensor window, triplet index 0–5 |
| `getStrongestTriplet()` | Strongest triplet numbered 1–6; 0 means none selected |
| `getMinimum(sensor)` / `getMaximum(sensor)` | Stored calibration extrema |
| `getConfig()` | Const reference to active configuration |

Sensor indices in the API are zero-based: index 0 is S1 and index 7 is S8. Out-of-range getter indices return zero/false rather than reporting an error.

## Threshold setter

```cpp
void setBlackThreshold(uint16_t threshold);
```

Sets the black-strength threshold. Values above 1000 are clamped to 1000. Call `classify()` again after changing the threshold to refresh the states.

## Position convention

The current source uses these weights:

`{0, 9362, 18724, 28086, 37449, 46811, 56173, 65535}`

The calculated position is a weighted average of eligible sensor strengths. The error convention is:

- Positive error: line is left of center.
- Negative error: line is right of center.
- Near-zero error: line is near the center.

The 0–65535 value is a scaled position coordinate, **not** 16-bit sensor measurement resolution. The ADS1115 single-ended conversion itself is a signed reading with a positive range up to 32767.

## Important implementation notes

- `read()` reads channels sequentially, not simultaneously. A failed read leaves the previous complete raw sample intact.
- A new read does not invalidate previously normalized, classified, or calculated state. Follow the recommended processing sequence after each successful read.
- The Adafruit ADS1X15 API used here does not provide a per-conversion I2C success flag through `readADC_SingleEnded()`; a nonnegative returned value should not be treated as complete proof of a healthy electrical connection.
- `isLineDetected()` currently means one or more sensors are classified black. Applications needing noise rejection should implement an additional multi-sample or multi-sensor criterion.
- API behavior may change in later versions. Pin documentation to the library version used by your project.
