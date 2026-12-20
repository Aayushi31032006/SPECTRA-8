# Hardware Setup

## Supported reference configuration

The initial reference configuration is an Arduino Nano, two ADS1115 ADCs, and an eight-channel analog reflective IR sensor array. The current source defaults are:

| Item | Default |
|---|---|
| ADC 1 I2C address | `0x48` |
| ADC 2 I2C address | `0x49` |
| ADS1115 gain | `GAIN_ONE` (±4.096 V full-scale range) |
| Sensor count | 8 |
| Black polarity | Black produces a higher raw ADC reading (`blackIsHigher = true`) |
| Default black-strength threshold | 600 / 1000 |
| Minimum calibration range | 100 raw ADC counts |

These are software defaults, not proof that every assembled sensor board has this electrical behavior. Verify the actual board before relying on them.

## I2C connections

| Arduino Nano | ADS1115 #1 | ADS1115 #2 |
|---|---|---|
| A4 / SDA | SDA | SDA |
| A5 / SCL | SCL | SCL |
| GND | GND | GND |
| Supply | VDD, according to module specification | VDD, according to module specification |

Both ADCs share the I2C bus. Their addresses must be different. Set the address-select pins/jumpers so the first is `0x48` and the second is `0x49`. Confirm with an I2C scanner.

Connect sensor analog outputs to the ADS1115 inputs according to the mapping below. The sensor board and ADCs must share a suitable ground reference.

## Sensor channel mapping

Sensor numbering is physical order from left to right when viewed from the robot's forward-facing sensor orientation.

| Sensor | Physical position | ADS1115 | Input |
|---|---|---|---|
| S1 | Leftmost | ADC #1 (`0x48`) | AIN3 |
| S2 |  | ADC #1 (`0x48`) | AIN2 |
| S3 |  | ADC #1 (`0x48`) | AIN1 |
| S4 |  | ADC #1 (`0x48`) | AIN0 |
| S5 |  | ADC #2 (`0x49`) | AIN3 |
| S6 |  | ADC #2 (`0x49`) | AIN2 |
| S7 |  | ADC #2 (`0x49`) | AIN1 |
| S8 | Rightmost | ADC #2 (`0x49`) | AIN0 |

The `channelMap` array in `SPECTRA8Config` can be changed for another PCB routing. The first four entries are read from ADC #1 and the last four from ADC #2.

## Electrical safety

- Never apply an analog input voltage above the ADS1115 supply rail or below its ground rail. The programmable gain setting does not make an input tolerant of voltages outside the ADC's electrical limits.
- `GAIN_ONE` selects a ±4.096 V ADC measurement range; it does not mean a 5 V input is safe when the ADS1115 is powered at 3.3 V.
- Check the exact ADS1115 breakout-board schematic and regulator/level-shifter design. Do not assume all modules have identical pull-ups or voltage tolerance.
- If the Nano is operating at 5 V, verify I2C pull-up voltage compatibility with the ADS1115 module before connecting SDA/SCL.
- Use a common ground between the Nano, ADC modules, and sensor board.
- Disconnect power before changing wiring.

## Sensor polarity check

Before calibration, use `Basic_SensorReading` and place the sensor over white and black surfaces at the intended operating height. Compare the raw values for each channel.

- If black consistently produces higher readings, use `blackIsHigher = true`.
- If black consistently produces lower readings, use `blackIsHigher = false`.

Do not infer polarity from the sensor component name alone. Surface, height, ambient light, resistor values, and board circuitry affect the readings.

## Scope

SPECTRA-8 is a sensor acquisition and processing library. It does not control motors, implement PID, or solve mazes. Those functions belong in the user's application layer.
