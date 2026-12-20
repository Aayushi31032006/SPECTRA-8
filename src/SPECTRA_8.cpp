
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

#include "SPECTRA_8.h"

namespace {

bool isValidConfig(const SPECTRA8Config &config) {
  if (config.adc1Address < 0x48 || config.adc1Address > 0x4B ||
      config.adc2Address < 0x48 || config.adc2Address > 0x4B ||
      config.adc1Address == config.adc2Address) {
    return false;
  }

  switch (config.gain) {
    case GAIN_TWOTHIRDS:
    case GAIN_ONE:
    case GAIN_TWO:
    case GAIN_FOUR:
    case GAIN_EIGHT:
    case GAIN_SIXTEEN:
      break;
    default:
      return false;
  }

  if (config.blackThreshold > 1000 ||
      config.minimumCalibrationRange == 0 ||
      config.minimumCalibrationRange > 32767 ||
      config.positionMinimumStrength > 1000) {
    return false;
  }

  for (uint8_t i = 0; i < SPECTRA8_SENSOR_COUNT; ++i) {
    if (config.channelMap[i] > 3) return false;
  }

  return true;
}

}

SPECTRA8::SPECTRA8() : wire_(&Wire), adc1Ready_(false), adc2Ready_(false),
  calibrationValid_(false), positionValid_(false), position_(0), error_(0),
  blackCount_(0), whiteCount_(0), leftCount_(0), rightCount_(0),
  blackPercent_(0), healthPercent_(0), strongestTriplet_(0) {
  config_.adc1Address = 0x48;
  config_.adc2Address = 0x49;
  config_.gain = GAIN_ONE;
  // Latest SPECTRA-8 wiring: S1=AIN3, S2=AIN2, S3=AIN1, S4=AIN0; same for ADC2.
  for (uint8_t i=0; i<8; ++i) config_.channelMap[i] = 3 - (i % 4);
  config_.blackIsHigher = true;
  config_.blackThreshold = 600;
  config_.minimumCalibrationRange = 100;
  config_.positionMinimumStrength = 100;
  resetCalibration();
}

bool SPECTRA8::begin(TwoWire *wire) { return begin(config_, wire); }

bool SPECTRA8::begin(const SPECTRA8Config &config, TwoWire *wire) {
  adc1Ready_ = adc2Ready_ = false;
  resetCalibration();
  if (!isValidConfig(config)) return false;

  config_ = config;
  wire_ = wire ? wire : &Wire;
  wire_->begin();
  adc1Ready_ = adc1_.begin(config_.adc1Address, wire_);
  adc2Ready_ = adc2_.begin(config_.adc2Address, wire_);
  if (adc1Ready_) adc1_.setGain(config_.gain);
  if (adc2Ready_) adc2_.setGain(config_.gain);
  return adc1Ready_ && adc2Ready_;
}

void SPECTRA8::resetCalibration() {
  for (uint8_t i=0; i<8; ++i) {
    raw_[i]=0; minimum_[i]=32767; maximum_[i]=0;
    normalized_[i]=0; strength_[i]=0; black_[i]=false; white_[i]=false;
  }
  for (uint8_t i=0; i<6; ++i) triplet_[i]=0;
  calibrationValid_=false; positionValid_=false;
  position_=0; error_=0;
  blackCount_=whiteCount_=leftCount_=rightCount_=blackPercent_=healthPercent_=strongestTriplet_=0;
}

bool SPECTRA8::read() {
  if (!adc1Ready_ || !adc2Ready_) return false;
  int16_t nextRaw[SPECTRA8_SENSOR_COUNT];
  for (uint8_t i=0; i<8; ++i) {
    uint8_t ch=config_.channelMap[i];
    nextRaw[i] = (i < 4) ? adc1_.readADC_SingleEnded(ch) : adc2_.readADC_SingleEnded(ch);
    if (nextRaw[i] < 0) return false;
  }
  for (uint8_t i=0; i<8; ++i) raw_[i] = nextRaw[i];
  return true;
}

bool SPECTRA8::calibrate(uint32_t durationMs) {
  if (!adc1Ready_ || !adc2Ready_) return false;
  resetCalibration();
  if (durationMs == 0) return false;
  uint32_t start=millis();
  while ((uint32_t)(millis()-start) < durationMs) {
    if (!read()) return false;
    for (uint8_t i=0; i<8; ++i) {
      if (raw_[i] < minimum_[i]) minimum_[i]=raw_[i];
      if (raw_[i] > maximum_[i]) maximum_[i]=raw_[i];
    }
    delay(5);
  }
  uint8_t valid=0;
  for (uint8_t i=0; i<8; ++i)
    if ((uint16_t)(maximum_[i]-minimum_[i]) >= config_.minimumCalibrationRange) ++valid;
  healthPercent_=(uint16_t)valid*100U/8U;
  calibrationValid_=(valid==8);
  return calibrationValid_;
}

bool SPECTRA8::normalize() {
  if (!calibrationValid_) return false;
  for (uint8_t i=0; i<8; ++i) {
    int32_t range=(int32_t)maximum_[i]-minimum_[i];
    if (range < config_.minimumCalibrationRange) return false;
    int32_t v=((int32_t)raw_[i]-minimum_[i])*1000L/range;
    if (v < 0) v = 0;
    if (v > 1000) v = 1000;
    normalized_[i]=(uint16_t)v;
    strength_[i]=config_.blackIsHigher ? normalized_[i] : (uint16_t)(1000-v);
  }
  return true;
}

void SPECTRA8::classify() {
  blackCount_=whiteCount_=leftCount_=rightCount_=0;
  for (uint8_t i=0; i<8; ++i) {
    black_[i]=(strength_[i] >= config_.blackThreshold);
    white_[i]=!black_[i];
    if (black_[i]) { ++blackCount_; if (i<4) ++leftCount_; else ++rightCount_; }
    else ++whiteCount_;
  }
  blackPercent_=(uint16_t)blackCount_*100U/8U;
}

void SPECTRA8::calculatePosition() {
  static const uint16_t weights[8]={0,9362,18724,28086,37449,46811,56173,65535};
  uint32_t numerator=0, denominator=0, maxStrength=0;
  strongestTriplet_=0;
  for (uint8_t i=0; i<6; ++i) {
    triplet_[i]=strength_[i]+strength_[i+1]+strength_[i+2];
    if (triplet_[i]>maxStrength) { maxStrength=triplet_[i]; strongestTriplet_=i+1; }
  }
  for (uint8_t i=0; i<8; ++i) if (strength_[i]>=config_.positionMinimumStrength) {
    numerator+=(uint32_t)strength_[i]*weights[i]; denominator+=strength_[i];
  }
  positionValid_=(denominator>0);
  if (!positionValid_) { position_=0; error_=0; return; }
  position_=numerator/denominator;
  // Required convention: positive=left, negative=right.
  error_=32768L-(int32_t)position_;
}

int16_t SPECTRA8::getRaw(uint8_t i) const { return i<8?raw_[i]:0; }
float SPECTRA8::getVoltage(uint8_t i) const {
  if (i >= 8) return 0.0f;
  float voltsPerCount = 0.000125f; // GAIN_ONE default: 0.125 mV/bit
  switch (config_.gain) {
    case GAIN_TWOTHIRDS: voltsPerCount = 0.0001875f; break;
    case GAIN_ONE:       voltsPerCount = 0.000125f;  break;
    case GAIN_TWO:       voltsPerCount = 0.0000625f; break;
    case GAIN_FOUR:      voltsPerCount = 0.00003125f; break;
    case GAIN_EIGHT:     voltsPerCount = 0.000015625f; break;
    case GAIN_SIXTEEN:   voltsPerCount = 0.0000078125f; break;
  }
  return (float)raw_[i] * voltsPerCount;
}
uint16_t SPECTRA8::getNormalized(uint8_t i) const { return i<8?normalized_[i]:0; }
uint16_t SPECTRA8::getBlackStrength(uint8_t i) const { return i<8?strength_[i]:0; }
bool SPECTRA8::isBlack(uint8_t i) const { return i<8 && black_[i]; }
bool SPECTRA8::isWhite(uint8_t i) const { return i<8 && white_[i]; }
bool SPECTRA8::isLineDetected() const { return blackCount_>0; }
bool SPECTRA8::isLineLost() const { return blackCount_==0; }
bool SPECTRA8::isCalibrationValid() const { return calibrationValid_; }
bool SPECTRA8::isPositionValid() const { return positionValid_; }
uint32_t SPECTRA8::getPosition() const { return position_; }
int32_t SPECTRA8::getError() const { return error_; }
uint8_t SPECTRA8::getBlackCount() const { return blackCount_; }
uint8_t SPECTRA8::getWhiteCount() const { return whiteCount_; }
uint8_t SPECTRA8::getLeftCount() const { return leftCount_; }
uint8_t SPECTRA8::getRightCount() const { return rightCount_; }
uint8_t SPECTRA8::getBlackPercent() const { return blackPercent_; }
uint8_t SPECTRA8::getChannelHealthPercent() const { return healthPercent_; }
uint16_t SPECTRA8::getTripletStrength(uint8_t i) const { return i<6?triplet_[i]:0; }
uint8_t SPECTRA8::getStrongestTriplet() const { return strongestTriplet_; }
int16_t SPECTRA8::getMinimum(uint8_t i) const { return i<8?minimum_[i]:0; }
int16_t SPECTRA8::getMaximum(uint8_t i) const { return i<8?maximum_[i]:0; }
void SPECTRA8::setBlackThreshold(uint16_t t) { config_.blackThreshold=(t>1000)?1000:t; }
const SPECTRA8Config &SPECTRA8::getConfig() const { return config_; }
