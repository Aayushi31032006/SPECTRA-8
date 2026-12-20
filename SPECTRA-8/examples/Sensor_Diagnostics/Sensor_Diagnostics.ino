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
    delay(250);
    return;
  }

  if (!spectra.normalize()) {
    Serial.println(F("Sensor normalization failed."));
    delay(250);
    return;
  }

  spectra.classify();
  spectra.calculatePosition();

  for (uint8_t i = 0; i < 8; i++) {
    Serial.print(F("S"));
    Serial.print(i + 1);

    Serial.print(F(" raw="));
    Serial.print(spectra.getRaw(i));

    Serial.print(F(" V="));
    Serial.print(spectra.getVoltage(i), 3);

    Serial.print(F(" norm="));
    Serial.print(spectra.getNormalized(i));

    Serial.print(F(" blackStrength="));
    Serial.print(spectra.getBlackStrength(i));

    Serial.print(F(" state="));
    Serial.println(spectra.isBlack(i) ? F("BLACK") : F("WHITE"));
  }

  Serial.print(F("Black="));
  Serial.print(spectra.getBlackCount());

  Serial.print(F(" White="));
  Serial.print(spectra.getWhiteCount());

  Serial.print(F(" Left="));
  Serial.print(spectra.getLeftCount());

  Serial.print(F(" Right="));
  Serial.println(spectra.getRightCount());

  Serial.print(F("Black percentage="));
  Serial.print(spectra.getBlackPercent());

  Serial.print(F("% Channel health="));
  Serial.print(spectra.getChannelHealthPercent());
  Serial.println('%');

  for (uint8_t t = 0; t < 6; t++) {
    Serial.print(F("Triplet "));
    Serial.print(t + 1);

    Serial.print(F(" (S"));
    Serial.print(t + 1);
    Serial.print('-');
    Serial.print(t + 3);

    Serial.print(F(")="));
    Serial.println(spectra.getTripletStrength(t));
  }

  Serial.print(F("Strongest triplet: "));
  Serial.println(spectra.getStrongestTriplet());

  if (spectra.isPositionValid()) {
    Serial.print(F("Position="));
    Serial.print(spectra.getPosition());

    Serial.print(F(" Error="));
    Serial.println(spectra.getError());
  } else {
    Serial.println(F("Line lost / position undefined"));
  }

  Serial.println();
  delay(250);
}
