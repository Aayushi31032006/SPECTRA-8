#include <Arduino.h>
#include <SPECTRA_8.h>
SPECTRA8 spectra;

#define SERIAL_BAUD       115200
#define CALIBRATION_TIME  10000UL

void setup() {
  Serial.begin(SERIAL_BAUD);

  if (!spectra.begin()) {
    Serial.println(F("ADS1115 initialization failed. Check I2C and power."));
    while (true) {
      delay(100);
    }
  }

  // Move every sensor over black and white during calibration.
  Serial.println(F("Calibrating: move all sensors over black and white surfaces."));

  if (!spectra.calibrate(CALIBRATION_TIME)) {
    Serial.println(F("Calibration failed. Check sensor readings and contrast."));
    while (true) {
      delay(100);
    }
  }

  Serial.println(F("Calibration complete."));
}

void loop() {
  if (!spectra.read()) {
    Serial.println(F("Sensor reading failed."));
    delay(500);
    return;
  }

  if (!spectra.normalize()) {
    Serial.println(F("Sensor normalization failed."));
    delay(500);
    return;
  }

  spectra.classify();

  for (uint8_t i = 0; i < 8; i++) {
    Serial.print('S');
    Serial.print(i + 1);
    Serial.print(':');

    Serial.print(spectra.isBlack(i) ? F("BLACK") : F("WHITE"));

    Serial.print('(');
    Serial.print(spectra.getBlackStrength(i));
    Serial.print(F(") "));
  }

  Serial.print(F("| B="));
  Serial.print(spectra.getBlackCount());

  Serial.print(F(" W="));
  Serial.print(spectra.getWhiteCount());

  Serial.print(F(" L="));
  Serial.print(spectra.getLeftCount());

  Serial.print(F(" R="));
  Serial.print(spectra.getRightCount());

  Serial.print(F(" | Line="));
  Serial.println(spectra.isLineDetected() ? F("DETECTED") : F("LOST"));

  delay(100);
}
