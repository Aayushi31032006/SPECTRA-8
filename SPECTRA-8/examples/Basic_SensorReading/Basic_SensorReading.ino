#include <SPECTRA_8.h>
SPECTRA8 spectra;

// Users can select 9600 or 115200
#define SPECTRA8_BAUD 115200

void setup() {
  Serial.begin(SPECTRA8_BAUD);

  if (!spectra.begin()) {
    Serial.println(F("ERROR: Check ADS1115 at 0x48 and 0x49, I2C connections and power."));

    while (true) {
      delay(100);
    }
  }

  Serial.println(F("SPECTRA-8 Basic Reading"));
  Serial.println(F("S1 = Leftmost | S8 = Rightmost"));
}

void loop() {
  if (!spectra.read()) {
    Serial.println(F("ERROR: ADC read failed"));
    delay(500);
    return;
  }

  for (uint8_t i = 0; i < 8; i++) {
    Serial.print('S');
    Serial.print(i + 1);

    Serial.print(F(" raw="));
    Serial.print(spectra.getRaw(i));

    Serial.print(F(" voltage="));
    Serial.print(spectra.getVoltage(i), 3);

    Serial.print(F(" V  "));
  }

  Serial.println();
  delay(250);
}
