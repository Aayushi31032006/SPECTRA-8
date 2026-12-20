# Troubleshooting

## Both ADCs are not detected

- Check that the configured addresses are distinct ADS1115 addresses from `0x48` through `0x4B`.
- Check SDA on Nano A4 and SCL on Nano A5.
- Check common ground and module supply voltage.
- Confirm that ADC #1 and ADC #2 have distinct addresses (`0x48` and `0x49` by default).
- Run an I2C scanner and verify that both addresses appear.
- Check I2C pull-up voltage compatibility with the Nano and ADS1115 boards.

## One ADC is detected but the other is not

- Check the missing module's address-select pin/jumper.
- Check its power, ground, SDA, and SCL connections.
- Check for an address conflict with another I2C device.
- Confirm the configuration addresses match the hardware.

## Raw readings remain zero or do not change

- Verify sensor power and ground.
- Verify analog output wiring to the correct AIN pin.
- Verify that the sensor output is within the ADS1115 input voltage limits.
- Check the sensor-to-surface distance and orientation.
- Test each sensor output with a multimeter if appropriate.
- Confirm the sensor board's analog output is not accidentally tied to ground or supply.

## Readings change in the opposite direction

Compare raw readings over black and white. Set `blackIsHigher` to `true` only when black gives the higher reading; otherwise set it to `false`. Recalibrate after changing polarity/configuration.

## Calibration returns false

The current implementation requires all eight channels to have a min-to-max raw range at least as large as `minimumCalibrationRange` (default 100). During calibration:

- Move every sensor over both black and white.
- Keep the sensor at its normal operating height.
- Confirm all channels respond to the surface change.
- Reduce the minimum range only if measurements show that the sensor genuinely has a smaller but reliable range; do not lower it merely to hide a wiring fault.

`begin(config)` also returns false without initializing the bus if the configuration uses duplicate/out-of-range ADC addresses, a channel number above 3, an unsupported gain, or thresholds/ranges outside their allowed limits.

## Black/white classification is wrong

- Confirm calibration succeeded.
- Confirm polarity.
- Inspect each channel's normalized value and black strength.
- Adjust the threshold based on measured data. The default is 600 out of 1000.
- Check ambient lighting, surface finish, sensor height, and sensor alignment.

## Position is invalid or unstable

- Confirm calibration and classification inputs are current.
- Check `isPositionValid()` before using position/error.
- Inspect all eight black-strength values.
- Check `positionMinimumStrength`; a value that is too high may exclude all sensors.
- Add application-level temporal filtering if the physical readings fluctuate.
- Ensure the physical left-to-right sensor order matches S1–S8 and the configured channel map.

## Position direction is reversed

The documented convention is positive error = line left, negative error = line right. Verify that S1 is physically leftmost and that the channel map is correct. Do not swap sign in application code until wiring/order has been verified.

## Reporting a bug

Include:

1. SPECTRA-8 library version or commit.
2. Arduino board and processor/bootloader selection.
3. Arduino IDE/CLI version and operating system.
4. Adafruit ADS1X15 and Adafruit BusIO versions.
5. Full compiler output or Serial Monitor log.
6. Wiring diagram/photo and ADC I2C scanner output.
7. Which example was run and what was expected versus observed.
