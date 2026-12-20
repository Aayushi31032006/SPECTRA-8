#include <assert.h>
#include <stdint.h>
#include "SPECTRA_8.h"

TwoWire Wire;
int16_t mockAdcValues[2][4] = {{100, 100, 100, 100}, {100, 100, 100, 100}};

static uint32_t clockMs = 0;
static bool changeDuringCalibration = false;

uint32_t millis() { return clockMs; }

void delay(uint32_t ms) {
  clockMs += ms;
  if (changeDuringCalibration) {
    changeDuringCalibration = false;
    for (uint8_t adc = 0; adc < 2; ++adc) {
      for (uint8_t channel = 0; channel < 4; ++channel) {
        mockAdcValues[adc][channel] = 400;
      }
    }
  }
}

static SPECTRA8Config defaultConfig() {
  SPECTRA8Config config;
  config.adc1Address = 0x48;
  config.adc2Address = 0x49;
  config.gain = GAIN_ONE;
  const uint8_t channels[8] = {3, 2, 1, 0, 3, 2, 1, 0};
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    config.channelMap[sensor] = channels[sensor];
  }
  config.blackIsHigher = true;
  config.blackThreshold = 600;
  config.minimumCalibrationRange = 100;
  config.positionMinimumStrength = 100;
  return config;
}

int main() {
  SPECTRA8Config config = defaultConfig();
  SPECTRA8 sensors;

  assert(sensors.begin(config));
  assert(sensors.read());
  assert(sensors.getRaw(0) == 100);
  assert(!sensors.calibrate(0));
  assert(!sensors.calibrate(20));
  assert(!sensors.isCalibrationValid());
  assert(sensors.getChannelHealthPercent() == 0);

  changeDuringCalibration = true;
  assert(sensors.calibrate(20));
  assert(sensors.isCalibrationValid());
  assert(sensors.getChannelHealthPercent() == 100);
  assert(sensors.normalize());
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(sensors.getNormalized(sensor) == 1000);
    assert(sensors.getBlackStrength(sensor) == 1000);
  }

  sensors.classify();
  assert(sensors.isLineDetected());
  assert(sensors.getBlackCount() == 8);
  assert(sensors.getWhiteCount() == 0);

  mockAdcValues[0][3] = 400;
  mockAdcValues[0][2] = 100;
  mockAdcValues[0][1] = 100;
  mockAdcValues[0][0] = 100;
  for (uint8_t channel = 0; channel < 4; ++channel) {
    mockAdcValues[1][channel] = 100;
  }

  assert(sensors.read());
  assert(sensors.getRaw(0) == 400);
  assert(sensors.getRaw(1) == 100);
  assert(sensors.getRaw(7) == 100);
  assert(sensors.normalize());
  sensors.classify();
  sensors.calculatePosition();
  assert(sensors.isPositionValid());
  assert(sensors.getPosition() == 0);
  assert(sensors.getError() > 0);
  assert(sensors.getTripletStrength(0) == 1000);
  assert(sensors.getStrongestTriplet() == 1);
  assert(sensors.getBlackCount() == 1);
  assert(sensors.getWhiteCount() == 7);
  assert(sensors.getLeftCount() == 1);
  assert(sensors.getRightCount() == 0);

  assert(!sensors.calibrate(0));
  assert(!sensors.isCalibrationValid());
  assert(!sensors.isPositionValid());
  assert(sensors.getChannelHealthPercent() == 0);
  assert(sensors.getBlackCount() == 0);
  assert(sensors.isLineLost());

  assert(sensors.getRaw(8) == 0);
  assert(sensors.getVoltage(8) == 0.0f);
  assert(sensors.getNormalized(8) == 0);
  assert(sensors.getBlackStrength(8) == 0);
  assert(!sensors.isBlack(8));
  assert(!sensors.isWhite(8));

  sensors.setBlackThreshold(2000);
  assert(sensors.getConfig().blackThreshold == 1000);
  sensors.setBlackThreshold(500);
  assert(sensors.getConfig().blackThreshold == 500);

  config.blackIsHigher = false;
  SPECTRA8 inverted;
  assert(inverted.begin(config));
  for (uint8_t adc = 0; adc < 2; ++adc) {
    for (uint8_t channel = 0; channel < 4; ++channel) {
      mockAdcValues[adc][channel] = 100;
    }
  }
  changeDuringCalibration = true;
  assert(inverted.calibrate(20));
  assert(inverted.normalize());
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(inverted.getBlackStrength(sensor) == 0);
  }
  inverted.classify();
  inverted.calculatePosition();
  assert(inverted.isLineLost());
  assert(!inverted.isPositionValid());
  return 0;
}
