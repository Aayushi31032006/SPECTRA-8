# Contributing

Thank you for considering a contribution to SPECTRA-8.

## Before opening an issue

- Check the README and relevant documentation under `docs/`.
- Search existing issues for the same behavior.
- Reproduce the problem with the smallest relevant example.
- Record the board, toolchain, dependency versions, wiring, and complete error output.

## Bug reports

A useful report includes the SPECTRA-8 version/commit, Arduino board and core version, Arduino IDE/CLI version, Adafruit ADS1X15 and BusIO versions, the example used, expected behavior, actual behavior, serial output, and wiring details.

## Pull requests

- Keep changes focused and explain the problem being solved.
- Preserve the documented sensor numbering convention unless a deliberate breaking change is proposed.
- Update examples and documentation when public behavior changes.
- Do not claim hardware compatibility without testing on that hardware.
- Include compile/test results and identify any tests that could not be run.
- Avoid adding motor control, PID, or maze-solving behavior to this sensor library; those belong in separate application projects.

## Development expectations

- Prefer clear, portable Arduino C++.
- Avoid dynamic memory allocation unless justified.
- Validate public configuration and input boundaries.
- Document blocking calls and failure behavior.
- Keep default behavior aligned with the documented reference SPECTRA-8 wiring.

## License

This project is distributed under the [MIT License](../LICENSE). Before contributing, make sure you have the right to provide your changes under those terms.
