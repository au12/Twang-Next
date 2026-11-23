/*
  TWANG Next - RFM69HCW radio setup, shared by the main unit and the controller.

  KEEP IN SYNC: copied into controller/TWANGController/. Edit it here, then run
  tools/sync-link.sh.

  RadioLib 8 changed its API: frequencies, bit rates and bandwidths became integers
  in Hz, and the receiver bandwidth is now counted on both sides of the carrier.
  RadioLib 7 takes floats in MHz / kbps / kHz with the bandwidth on one side. These
  helpers hide the difference so both versions build and tune the radio identically.
*/
#pragma once
#include <RadioLib.h>
#include "twang_link.h"

namespace twlink {

#if defined(RADIOLIB_VERSION_MAJOR) && RADIOLIB_VERSION_MAJOR >= 8
#define TWANG_RADIOLIB_8 1
#else
#define TWANG_RADIOLIB_8 0
#endif

// Move to one of the link frequencies (kHz). Returns a RadioLib status code.
inline int16_t rfTune(RF69& radio, uint32_t khz) {
#if TWANG_RADIOLIB_8
  return radio.setFrequency(clampChannelKhz(khz) * 1000UL);
#else
  return radio.setFrequency(clampChannelKhz(khz) / 1000.0f);
#endif
}

// Find the module and configure everything both ends must agree on.
// Returns RADIOLIB_ERR_NONE when the radio is ready (in standby).
inline int16_t rfBegin(RF69& radio, uint32_t khz, uint8_t netId) {
#if TWANG_RADIOLIB_8
  ConfigFSK_t cfg;
  cfg.frequency = clampChannelKhz(khz) * 1000UL;
  cfg.bitRate = BITRATE_BPS;
  cfg.frequencyDeviation = FREQ_DEV_HZ;
  cfg.receiverBandwidth = 2 * RX_BW_SSB_HZ;  // RadioLib 8 counts both sidebands
  cfg.power = 10;                            // replaced below by the high-power path setting
  cfg.preambleLength = PREAMBLE_BITS;
  int16_t st = radio.begin(cfg);
#else
  int16_t st = radio.begin(clampChannelKhz(khz) / 1000.0f, BITRATE_BPS / 1000.0f, FREQ_DEV_HZ / 1000.0f,
                           RX_BW_SSB_HZ / 1000.0f, 10, PREAMBLE_BITS);
#endif
  if (st != RADIOLIB_ERR_NONE) return st;
  uint8_t sw[4];
  syncWord(netId, sw);
  // The HCW only has its PA_BOOST output wired, so it must use the high-power path.
  if ((st = radio.setOutputPower(TX_POWER_DBM, true)) != RADIOLIB_ERR_NONE) return st;
  if ((st = radio.setDataShaping(RADIOLIB_SHAPING_0_5)) != RADIOLIB_ERR_NONE) return st;
  if ((st = radio.setEncoding(RADIOLIB_ENCODING_WHITENING)) != RADIOLIB_ERR_NONE) return st;
  if ((st = radio.setCrcFiltering(true)) != RADIOLIB_ERR_NONE) return st;
  if ((st = radio.variablePacketLengthMode(32)) != RADIOLIB_ERR_NONE) return st;
  return radio.setSyncWord(sw, 4);
}

// Change the network ID (sync word) on a running radio. Leaves it in standby.
inline int16_t rfSetNetwork(RF69& radio, uint8_t netId) {
  uint8_t sw[4];
  syncWord(netId, sw);
  radio.standby();
  return radio.setSyncWord(sw, 4);
}

}  // namespace twlink
