#include <SPECTRA_8.h>
SPECTRA8 spectra;

#define SERIAL_BAUD 115200
#define CALIBRATION_TIME 10000UL

void setup() {
  Serial.begin(SERIAL_BAUD);

  SPECTRA8Config cfg;

  cfg.adc1Address = 0x48;
  cfg.adc2Address = 0x49;
  cfg.gain = GAIN_ONE;

  // Sensor order: S1 is leftmost and S8 is rightmost.
  const uint8_t channelMap[8] = {3, 2, 1, 0, 3, 2, 1, 0};

  for (uint8_t i = 0; i < 8; i++) {
    cfg.channelMap[i] = channelMap[i];
  }

  cfg.blackIsHigher = true;
  cfg.blackThreshold = 600;
  cfg.minimumCalibrationRange = 100;
  cfg.positionMinimumStrength = 100;

  if (!spectra.begin(cfg)) {
    Serial.println(F("ADS1115 initialization failed."));
    while (true) {
      delay(100);
    }
  }

  Serial.println(F("Move all sensors over black and white for calibration."));

  if (!spectra.calibrate(CALIBRATION_TIME)) {
    Serial.println(F("Calibration failed."));
    while (true) {
      delay(100);
    }
  }

  Serial.println(F("Calibration complete."));
}

void loop() {
  if (!spectra.read()) {
    Serial.println(F("Sensor reading failed."));
    delay(100);
    return;
  }

  if (!spectra.normalize()) {
    Serial.println(F("Sensor normalization failed."));
    delay(100);
    return;
  }

  spectra.classify();
  spectra.calculatePosition();

  Serial.print(F("Black sensors: "));
  Serial.print(spectra.getBlackCount());

  Serial.print(F(" | Position: "));

  if (spectra.isPositionValid()) {
    Serial.println(spectra.getPosition());
  } else {
    Serial.println(F("LINE LOST"));
  }

  delay(100);
}
