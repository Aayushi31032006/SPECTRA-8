
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "SPECTRA_8.h"

extern int16_t mockAdcValues[4][4];
extern bool mockAdcBeginResults[4];
extern uint8_t mockAdcBeginCalls[4];
extern int16_t mockDelayedAdcValues[4][4];
extern bool mockChangeAdcValuesOnDelay;
extern uint32_t mockClockMs;

static void resetMocks() {
  mockClockMs = 0;
  mockChangeAdcValuesOnDelay = false;
  for (uint8_t adc = 0; adc < 4; ++adc) {
    mockAdcBeginResults[adc] = true;
    mockAdcBeginCalls[adc] = 0;
    for (uint8_t channel = 0; channel < 4; ++channel) {
      mockAdcValues[adc][channel] = 100;
      mockDelayedAdcValues[adc][channel] = 400;
    }
  }
}

static SPECTRA8Config defaultConfig() {
  SPECTRA8 sensors;
  return sensors.getConfig();
}

static void testDefaultConfigurationAndReadMapping() {
  resetMocks();
  SPECTRA8 sensors;
  const SPECTRA8Config &config = sensors.getConfig();

  assert(config.adc1Address == 0x48);
  assert(config.adc2Address == 0x49);
  assert(config.gain == GAIN_ONE);
  assert(config.blackIsHigher);
  assert(config.blackThreshold == 600);
  assert(config.minimumCalibrationRange == 100);
  assert(config.positionMinimumStrength == 100);

  const uint8_t expectedChannels[8] = {3, 2, 1, 0, 3, 2, 1, 0};
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(config.channelMap[sensor] == expectedChannels[sensor]);
  }

  for (uint8_t adc = 0; adc < 4; ++adc) {
    for (uint8_t channel = 0; channel < 4; ++channel) {
      mockAdcValues[adc][channel] = (adc + 1) * 100 + channel;
    }
  }

  assert(sensors.begin());
  assert(mockAdcBeginCalls[0] == 1);
  assert(mockAdcBeginCalls[1] == 1);
  assert(sensors.read());
  assert(sensors.getRaw(0) == 103);
  assert(sensors.getRaw(1) == 102);
  assert(sensors.getRaw(4) == 203);
  assert(sensors.getRaw(7) == 200);
  assert(sensors.getVoltage(0) > 0.0128f);
  assert(sensors.getVoltage(0) < 0.0129f);
}

static void testInvalidConfigurationIsRejectedBeforeInitialization() {
  SPECTRA8Config config = defaultConfig();

  config.adc2Address = config.adc1Address;
  resetMocks();
  SPECTRA8 duplicateAddress;
  assert(!duplicateAddress.begin(config));
  assert(mockAdcBeginCalls[0] == 0);

  config = defaultConfig();
  config.adc1Address = 0x4C;
  resetMocks();
  SPECTRA8 invalidAddress;
  assert(!invalidAddress.begin(config));
  assert(mockAdcBeginCalls[0] == 0);

  config = defaultConfig();
  config.channelMap[7] = 4;
  resetMocks();
  SPECTRA8 invalidChannel;
  assert(!invalidChannel.begin(config));
  assert(mockAdcBeginCalls[0] == 0);

  config = defaultConfig();
  config.gain = static_cast<adsGain_t>(99);
  resetMocks();
  SPECTRA8 invalidGain;
  assert(!invalidGain.begin(config));

  config = defaultConfig();
  config.blackThreshold = 1001;
  resetMocks();
  SPECTRA8 invalidThreshold;
  assert(!invalidThreshold.begin(config));

  config = defaultConfig();
  config.minimumCalibrationRange = 0;
  resetMocks();
  SPECTRA8 zeroCalibrationRange;
  assert(!zeroCalibrationRange.begin(config));

  config = defaultConfig();
  config.minimumCalibrationRange = 32768;
  resetMocks();
  SPECTRA8 impossibleCalibrationRange;
  assert(!impossibleCalibrationRange.begin(config));

  config = defaultConfig();
  config.positionMinimumStrength = 1001;
  resetMocks();
  SPECTRA8 invalidPositionStrength;
  assert(!invalidPositionStrength.begin(config));
}

static void testAdcInitializationFailure() {
  resetMocks();
  mockAdcBeginResults[1] = false;
  SPECTRA8 sensors;

  assert(!sensors.begin());
  assert(!sensors.read());
  assert(mockAdcBeginCalls[0] == 1);
  assert(mockAdcBeginCalls[1] == 1);
}

static void testReadFailureDoesNotPartiallyUpdateRawValues() {
  resetMocks();
  SPECTRA8 sensors;
  assert(sensors.begin());
  assert(sensors.read());

  int16_t previous[8];
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    previous[sensor] = sensors.getRaw(sensor);
    mockAdcValues[sensor < 4 ? 0 : 1][3 - (sensor % 4)] += 500;
  }
  mockAdcValues[1][1] = -1;

  assert(!sensors.read());
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(sensors.getRaw(sensor) == previous[sensor]);
  }

  mockAdcValues[1][1] = 601;
  assert(sensors.read());
  assert(sensors.getRaw(0) == 600);
  assert(sensors.getRaw(6) == 601);
}

static void testCalibrationClassificationAndPosition() {
  resetMocks();
  SPECTRA8 sensors;
  assert(sensors.begin());
  mockChangeAdcValuesOnDelay = true;

  assert(sensors.calibrate(10));
  assert(sensors.isCalibrationValid());
  assert(sensors.getChannelHealthPercent() == 100);
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(sensors.getMinimum(sensor) == 100);
    assert(sensors.getMaximum(sensor) == 400);
  }

  assert(sensors.read());
  assert(sensors.normalize());
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(sensors.getNormalized(sensor) == 1000);
    assert(sensors.getBlackStrength(sensor) == 1000);
  }

  sensors.classify();
  sensors.calculatePosition();
  assert(sensors.isLineDetected());
  assert(!sensors.isLineLost());
  assert(sensors.getBlackCount() == 8);
  assert(sensors.getWhiteCount() == 0);
  assert(sensors.getLeftCount() == 4);
  assert(sensors.getRightCount() == 4);
  assert(sensors.getBlackPercent() == 100);
  assert(sensors.isPositionValid());
  assert(sensors.getPosition() > 32700);
  assert(sensors.getPosition() < 32800);
  assert(sensors.getError() == 32768 - static_cast<int32_t>(sensors.getPosition()));
  assert(sensors.getTripletStrength(0) == 3000);
  assert(sensors.getStrongestTriplet() == 1);

  for (uint8_t adc = 0; adc < 2; ++adc) {
    for (uint8_t channel = 0; channel < 4; ++channel) {
      mockAdcValues[adc][channel] = 100;
    }
  }
  mockAdcValues[0][3] = 400;
  assert(sensors.read());
  assert(sensors.normalize());
  sensors.classify();
  sensors.calculatePosition();
  assert(sensors.getBlackCount() == 1);
  assert(sensors.getWhiteCount() == 7);
  assert(sensors.getLeftCount() == 1);
  assert(sensors.getRightCount() == 0);
  assert(sensors.getPosition() == 0);
  assert(sensors.getError() == 32768);
  assert(sensors.getTripletStrength(0) == 1000);
  assert(sensors.getStrongestTriplet() == 1);

  for (uint8_t adc = 0; adc < 2; ++adc) {
    for (uint8_t channel = 0; channel < 4; ++channel) {
      mockAdcValues[adc][channel] = 100;
    }
  }
  mockAdcValues[1][0] = 400;
  assert(sensors.read());
  assert(sensors.normalize());
  sensors.classify();
  sensors.calculatePosition();
  assert(sensors.getBlackCount() == 1);
  assert(sensors.getLeftCount() == 0);
  assert(sensors.getRightCount() == 1);
  assert(sensors.getPosition() == 65535);
  assert(sensors.getError() < 0);
  assert(sensors.getTripletStrength(5) == 1000);
  assert(sensors.getStrongestTriplet() == 6);

  sensors.setBlackThreshold(2000);
  assert(sensors.getConfig().blackThreshold == 1000);
  sensors.setBlackThreshold(500);
  assert(sensors.getConfig().blackThreshold == 500);

  assert(!sensors.calibrate(0));
  assert(!sensors.isCalibrationValid());
  assert(!sensors.isPositionValid());
  assert(sensors.getChannelHealthPercent() == 0);
  assert(sensors.getBlackCount() == 0);
  assert(sensors.isLineLost());
}

static void testInvertedPolarityAndInsufficientCalibration() {
  resetMocks();
  SPECTRA8Config config = defaultConfig();
  config.blackIsHigher = false;
  SPECTRA8 inverted;
  assert(inverted.begin(config));
  mockChangeAdcValuesOnDelay = true;
  assert(inverted.calibrate(10));
  assert(inverted.read());
  assert(inverted.normalize());
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(inverted.getBlackStrength(sensor) == 0);
  }

  for (uint8_t adc = 0; adc < 2; ++adc) {
    for (uint8_t channel = 0; channel < 4; ++channel) {
      mockAdcValues[adc][channel] = 100;
    }
  }
  assert(inverted.read());
  assert(inverted.normalize());
  for (uint8_t sensor = 0; sensor < 8; ++sensor) {
    assert(inverted.getBlackStrength(sensor) == 1000);
  }

  resetMocks();
  SPECTRA8 insufficient;
  assert(insufficient.begin());
  assert(!insufficient.calibrate(10));
  assert(!insufficient.isCalibrationValid());
  assert(insufficient.getChannelHealthPercent() == 0);
  assert(insufficient.getMinimum(0) == 100);
  assert(insufficient.getMaximum(0) == 100);
}

static void testOutOfRangeGetters() {
  resetMocks();
  SPECTRA8 sensors;
  assert(sensors.getRaw(8) == 0);
  assert(sensors.getVoltage(8) == 0.0f);
  assert(sensors.getNormalized(8) == 0);
  assert(sensors.getBlackStrength(8) == 0);
  assert(!sensors.isBlack(8));
  assert(!sensors.isWhite(8));
  assert(sensors.getTripletStrength(6) == 0);
  assert(sensors.getMinimum(8) == 0);
  assert(sensors.getMaximum(8) == 0);
}

int main() {
  testDefaultConfigurationAndReadMapping();
  testInvalidConfigurationIsRejectedBeforeInitialization();
  testAdcInitializationFailure();
  testReadFailureDoesNotPartiallyUpdateRawValues();
  testCalibrationClassificationAndPosition();
  testInvertedPolarityAndInsufficientCalibration();
  testOutOfRangeGetters();
  puts("All SPECTRA-8 host tests passed.");
  return 0;
}
