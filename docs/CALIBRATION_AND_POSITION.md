# Calibration, Detection, and Line Position

## Why calibration is required

Reflective IR readings vary with sensor-to-surface distance, sensor components, ambient light, surface material, and analog circuitry. SPECTRA-8 therefore records a minimum and maximum raw value independently for each of its eight channels.

## Calibration procedure

The default calibration interval is 10 seconds.

1. Place the sensor array at its intended operating height.
2. Start the `Automatic_Sensors_Calibration` example.
3. During the calibration interval, move the complete array so every sensor sees both the black line and the white background.
4. Keep the array at approximately the same height and orientation used during operation.
5. Check the returned calibration result and channel-health percentage.
6. If calibration fails, inspect the raw values and ensure every channel has a sufficiently large black-to-white range.

Calibration is a blocking call. The current implementation samples repeatedly with a 5 ms delay. It resets previous calibration and derived state before starting. A zero-duration request returns false, and a read failure during calibration also returns false.

## Normalization

For each sensor, the implementation calculates:

`normalized = (raw - minimum) * 1000 / (maximum - minimum)`

The result is clamped to 0–1000. The normalized value is relative to that channel's own calibration range.

Black strength is then calculated as:

- `blackIsHigher = true`: black strength equals normalized value.
- `blackIsHigher = false`: black strength equals `1000 - normalized`.

This means `normalized` and `blackStrength` have different meanings when black produces lower readings.

## Black/white classification

A sensor is classified black when:

`blackStrength >= blackThreshold`

The default threshold is 600. This is a starting value, not a universal optimum. Tune it using measured readings under the actual operating conditions. `setBlackThreshold()` accepts 0–1000 and clamps larger values.

The current `isLineDetected()` implementation returns true if at least one sensor is classified black. It does not debounce noise or require adjacent sensors. Applications should add filtering or persistence checks when needed.

## Position and error

The position calculation uses eight fixed coordinates distributed from 0 (S1, left) to 65535 (S8, right). Eligible sensor strengths are averaged using their weights.

- Position near 0: line response is toward the leftmost sensor.
- Position near 32768: line response is near the array center.
- Position near 65535: line response is toward the rightmost sensor.

Error is calculated as:

`error = 32768 - position`

Therefore, positive error means the line is left of center and negative error means the line is right of center.

If no sensor strength reaches `positionMinimumStrength`, position is invalid and the stored position/error are set to zero. Always check `isPositionValid()` before using the position or error in control logic.

## Six overlapping triplets

The library also calculates six three-sensor sums:

- Triplet 1: S1 + S2 + S3
- Triplet 2: S2 + S3 + S4
- Triplet 3: S3 + S4 + S5
- Triplet 4: S4 + S5 + S6
- Triplet 5: S5 + S6 + S7
- Triplet 6: S6 + S7 + S8

`getStrongestTriplet()` returns 1–6 for the strongest sum, or 0 when no nonzero triplet is selected.

## Important distinction about 16-bit values

The 0–65535 position is a coordinate scale chosen by the library. It does not turn the ADS1115 into a 16-bit unsigned single-ended sensor. ADS1115 single-ended readings are represented by the Adafruit library as signed 16-bit values, with positive measurements up to 32767. Calibration maps those readings into a convenient 0–1000 strength scale, and position is then mapped to 0–65535.
