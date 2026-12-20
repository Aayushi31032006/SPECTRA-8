
# Changelog

All notable changes to SPECTRA-8 will be documented in this file.

## Unreleased

- Validate ADC configuration before initializing hardware and retain the last complete sample after a failed read.
- Add host unit tests, include them in GitHub Actions, and use Arduino's standard `keywords.txt` filename.
- Align Arduino library metadata and user-facing documentation with the SPECTRA-8 project name.

## [0.1.0] - Initial Development Release

### Added

- Initial SPECTRA-8 Arduino library structure.
- Support for 8 analog IR sensor channels.
- Dual ADS1115 ADC integration.
- Configurable ADC addresses.
- Configurable sensor channel mapping.
- Raw ADC acquisition.
- Voltage conversion.
- Automatic sensor calibration.
- Sensor normalization.
- Black and white surface classification.
- Line position calculation.
- Sensor diagnostics.
- Initial Arduino examples.
- Technical documentation.

### Documentation

- Added installation instructions.
- Added hardware configuration information.
- Added testing documentation.
- Added contributor information.
- Added MIT License.

### Contributors

- Aayushi Jitendra Ramani
- Jiya Modak
- Tanvi Gopale
- Aryan Ramesh Chandran

---

## Upcoming

- Expanded Arduino board compatibility testing.
- Additional sensor diagnostics.
- Improved documentation.
- Further hardware verification.
- Additional robotics examples.
