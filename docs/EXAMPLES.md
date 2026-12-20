# Examples Guide

All examples are located under `examples/` and are intended to be opened from the Arduino IDE **File → Examples → SPECTRA-8** menu after installation.

| Example | Purpose | Prerequisite |
|---|---|---|
| `Basic_SensorReading` | Initialize both ADS1115 devices and print raw sensor readings | Correct wiring and I2C addresses |
| `Automatic_Sensors_Calibration` | Calibrate each channel and display normalized values | Move all sensors over black and white during calibration |
| `Black_White_LineDetection` | Display per-sensor black/white states and counts | Successful calibration |
| `LinePosition` | Display weighted line position and signed error | Successful calibration and confirmed polarity |
| `Sensor_Diagnostics` | Display raw/voltage/normalized/strength/state and summary diagnostics | Successful calibration for processed values |
| `CustomConfiguration` | Demonstrate configuring addresses, gain, mapping, polarity, and thresholds | Understand your actual PCB wiring |

## Recommended order

Run the examples in this order: `Basic_SensorReading` → `Automatic_Sensors_Calibration` → `Black_White_LineDetection` → `LinePosition` → `Sensor_Diagnostics` → `CustomConfiguration`.

Do not interpret normalized values, black/white states, or line position before calibration has succeeded. If raw readings do not change when moving between black and white, resolve the electrical or sensor issue first.

## Serial Monitor

Use the baud rate specified in the individual example's `Serial.begin(...)` statement. If the Serial Monitor shows unreadable characters, match its baud rate to the sketch.

## What the examples do not do

These examples do not drive motors, implement PID, perform maze solving, or guarantee a particular robot speed or steering response. They demonstrate sensor acquisition and sensor-side processing only.
