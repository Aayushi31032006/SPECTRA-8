# Testing and Compatibility

## Release status

SPECTRA-8 `0.2.0` is an unreleased development candidate. The presence of this test plan does not mean every test has passed. Results below identify the checks completed so far; do not claim that the library is fully tested, production-ready, or compatible with every Arduino board.

## Validation layers

### 1. Static/source review

- Check array bounds and sensor index handling.
- Check calibration behavior for zero/insufficient ranges.
- Check configuration validation, including channel values and duplicate ADC addresses.
- Check behavior after partial/failed reads.
- Check integer overflow and scaling boundaries.
- Review blocking behavior and timing assumptions.

### 2. Compile matrix

Compile the library and every example using documented versions of the Arduino core and Adafruit dependencies. The initial target should be Arduino Nano (ATmega328P). Additional boards should be listed only after they are actually compiled.

| Board / core | Toolchain version | Dependency versions | Examples compiled | Result | Date / CI link |
|---|---|---|---|---|---|
| Arduino Nano (ATmega328P) | Not yet recorded | Not yet recorded | Not yet verified | Pending | — |

### 3. Automated logic tests

Where practical, test the processing logic independently of hardware using controlled sample values or a mock ADC layer. At minimum, cover:

- All sensors at calibrated minimum and maximum.
- Black-higher and black-lower polarity.
- Values below/above calibration extrema and clamping.
- Zero-duration calibration and calibration with insufficient range.
- Position at left, center, and right.
- No eligible strength and invalid position handling.
- Threshold boundaries at 0 and 1000.
- Invalid sensor indices and invalid channel mappings.
- Failed ADC initialization and failed/partial reads.

### 4. Physical hardware tests

On a real reference assembly:

- Verify both I2C addresses.
- Verify all eight sensor-to-channel mappings individually.
- Record raw values over black and white for every channel.
- Confirm polarity and calibration range for each channel.
- Verify classification at the intended height and ambient lighting.
- Move a line from left to center to right and confirm position/error direction.
- Run a sustained reading test and record resets, lockups, missed reads, and drift.
- Repeat after power cycling.

### 5. User acceptance

Have a second person follow only the installation and hardware documentation on a clean Arduino IDE installation. Record any unclear step, dependency issue, compile error, or wiring ambiguity and update the docs.

## Results log

| Test | Status | Evidence |
|---|---|---|
| Library source compile against mock interfaces | Passed locally | `g++ -std=c++11 -Wall -Wextra -Werror` |
| Host-side unit tests | Passed locally | Mock Arduino/ADS1115 interfaces |
| All six example syntax checks against mock interfaces | Passed locally | `g++ -std=c++11 -Wall -Wextra -Werror -fsyntax-only` |
| Basic_SensorReading compile | Pending | Not recorded |
| Automatic_Sensors_Calibration compile | Pending | Not recorded |
| Black_White_LineDetection compile | Pending | Not recorded |
| LinePosition compile | Pending | Not recorded |
| Sensor_Diagnostics compile | Pending | Not recorded |
| CustomConfiguration compile | Pending | Not recorded |
| Dual-ADS1115 hardware test | Pending | Not recorded |
| Eight-channel mapping test | Pending | Not recorded |
| Black/white polarity test | Pending | Not recorded |
| Calibration repeatability test | Pending | Not recorded |
| Position left/center/right test | Pending | Not recorded |
| Second-user clean installation | Pending | Not recorded |

## Release gate

A stable release should not be tagged until:

1. All examples compile on the declared reference board/toolchain.
2. Automated logic tests pass.
3. Physical hardware tests pass on the documented reference assembly.
4. Documentation matches the actual tested wiring and behavior.
5. Known limitations and supported configurations are stated clearly.
6. CI/build evidence and hardware test evidence are linked or summarized here.

Compatibility claims must be specific. For example, “compiled with Arduino AVR Boards version X and tested on an Arduino Nano ATmega328P with Adafruit ADS1X15 version Y” is meaningful; “works with every Arduino” is not.
