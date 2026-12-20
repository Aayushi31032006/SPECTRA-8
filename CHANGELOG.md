# Changelog

## Unreleased — 0.2.0 development candidate
- Flattened the repository so the GitHub ZIP has the Arduino library structure at its root; corrected ZIP-install metadata.
- Updated installation, calibration, API and verification documentation.
- Added host-side tests with mock Arduino/ADS1115 interfaces.
- Reject zero-duration calibration and clear derived state when calibration resets.
- Configuration validation and transactional ADC reads remain planned, not implemented.

## 0.1.0
- Initial development version with two-ADS1115 acquisition, per-channel calibration, black/white classification, weighted position and six examples.
- Hardware defaults use S1..S8 mapping AIN3..AIN0 on each ADS1115 and black-higher polarity.
