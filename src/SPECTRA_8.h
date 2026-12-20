

/*
 * SPECTRA-8
 * 8-Channel Analog IR Sensor Library for Arduino
 * Using Dual ADS1115 ADCs
 *
 * Project Contributors:
 *
 * Lead Contributor:
 * Aayushi Jitendra Ramani
 *
 * Second Lead Contributor:
 * Jiya Modak
 *
 * Contributors:
 * Tanvi Gopale
 * Aryan Ramesh Chandran
 *
 * License: MIT
 */
#ifndef SPECTRA8_H
#define SPECTRA8_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>

#define SPECTRA8_SENSOR_COUNT 8

struct SPECTRA8Config {
  uint8_t adc1Address;
  uint8_t adc2Address;
  adsGain_t gain;
  // S1..S4 use ADC1; S5..S8 use ADC2. Values are ADS1115 AIN channel numbers.
  uint8_t channelMap[8];
  // true when black produces a larger raw ADC value than white.
  bool blackIsHigher;
  uint16_t blackThreshold;       // 0..1000 black-strength threshold
  uint16_t minimumCalibrationRange;
  uint16_t positionMinimumStrength;
};

class SPECTRA8 {
public:
  SPECTRA8();
  bool begin(TwoWire *wire = &Wire);
  bool begin(const SPECTRA8Config &config, TwoWire *wire = &Wire);
  bool read();
  bool calibrate(uint32_t durationMs = 10000UL);
  bool normalize();
  void classify();
  void calculatePosition();

  int16_t getRaw(uint8_t sensor) const;
  float getVoltage(uint8_t sensor) const;
  uint16_t getNormalized(uint8_t sensor) const;
  uint16_t getBlackStrength(uint8_t sensor) const;
  bool isBlack(uint8_t sensor) const;
  bool isWhite(uint8_t sensor) const;
  bool isLineDetected() const;
  bool isLineLost() const;
  bool isCalibrationValid() const;
  bool isPositionValid() const;
  uint32_t getPosition() const;
  int32_t getError() const;
  uint8_t getBlackCount() const;
  uint8_t getWhiteCount() const;
  uint8_t getLeftCount() const;
  uint8_t getRightCount() const;
  uint8_t getBlackPercent() const;
  uint8_t getChannelHealthPercent() const;
  uint16_t getTripletStrength(uint8_t triplet) const;
  uint8_t getStrongestTriplet() const; // 1..6, 0 means none
  int16_t getMinimum(uint8_t sensor) const;
  int16_t getMaximum(uint8_t sensor) const;
  void setBlackThreshold(uint16_t threshold);
  const SPECTRA8Config &getConfig() const;

private:
  Adafruit_ADS1115 adc1_, adc2_;
  TwoWire *wire_;
  SPECTRA8Config config_;
  int16_t raw_[8], minimum_[8], maximum_[8];
  uint16_t normalized_[8], strength_[8], triplet_[6];
  bool black_[8], white_[8];
  bool adc1Ready_, adc2Ready_, calibrationValid_, positionValid_;
  uint32_t position_;
  int32_t error_;
  uint8_t blackCount_, whiteCount_, leftCount_, rightCount_, blackPercent_, healthPercent_, strongestTriplet_;
  void resetCalibration();
};

#endif
