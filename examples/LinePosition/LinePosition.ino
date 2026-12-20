#include <SPECTRA_8.h>
SPECTRA8 spectra;

#define SERIAL_BAUD 115200
#define CALIBRATION_TIME 10000UL

void setup() {
  Serial.begin(SERIAL_BAUD);

  if (!spectra.begin()) {
    Serial.println(F("ADS1115 initialization failed."));
    while (true) {
      delay(100);
    }
  }

  // Move all eight sensors over black and white surfaces.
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

  if (!spectra.isPositionValid()) {
    Serial.println(F("LINE LOST - position undefined"));
  } else {
    Serial.print(F("Position: "));
    Serial.print(spectra.getPosition());

    Serial.print(F(" | Center: 32768"));

    Serial.print(F(" | Error: "));
    Serial.print(spectra.getError());

    Serial.print(F(" | Direction: "));

    if (spectra.getError() > 0) {
      Serial.println(F("LEFT"));
    } else if (spectra.getError() < 0) {
      Serial.println(F("RIGHT"));
    } else {
      Serial.println(F("CENTER"));
    }
  }

  delay(50);
}
