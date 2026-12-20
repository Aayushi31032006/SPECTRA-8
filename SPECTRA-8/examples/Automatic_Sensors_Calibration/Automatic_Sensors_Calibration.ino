#include <SPECTRA_8.h>
SPECTRA8 spectra;

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  if (!spectra.begin()) { Serial.println(F("ADS1115 initialization failed")); while (1) delay(100); }
  Serial.println(F("Move every sensor across BOTH black line and white surface for 10 seconds."));
  Serial.println(F("Starting calibration..."));
  bool ok=spectra.calibrate(10000UL);
  Serial.println(ok ? F("CALIBRATION VALID") : F("CALIBRATION FAILED: check sensor contrast/wiring"));
  for (uint8_t i=0; i<8; ++i) {
    Serial.print(F("S")); Serial.print(i+1);
    Serial.print(F(" MIN=")); Serial.print(spectra.getMinimum(i));
    Serial.print(F(" MAX=")); Serial.println(spectra.getMaximum(i));
  }
  Serial.print(F("Channel health: ")); Serial.print(spectra.getChannelHealthPercent()); Serial.println('%');
}
void loop() {
  if (spectra.isCalibrationValid() && spectra.read() && spectra.normalize()) {
    for (uint8_t i=0; i<8; ++i) { Serial.print(spectra.getNormalized(i)); Serial.print(i==7?'\n':'\t'); }
  } else Serial.println(F("Calibration/read/normalization invalid"));
  delay(500);
}
