#pragma once
#include "esphome.h"

class CSPS {
public:
  CSPS(uint8_t csps_addr, uint8_t rom_addr, bool enable_checksum);

  String get_rom(uint8_t addr, uint8_t len);
  String get_spn() { return get_rom(0x12, 0x0A); }
  String get_mfg() { return get_rom(0x1D, 0x08); }
  String get_mfr() { return get_rom(0x2C, 0x05); }
  String get_name() { return get_rom(0x32, 0x1A); }
  String get_okn() { return get_rom(0x4D, 0x0A); }
  String get_ct() { return get_rom(0x5B, 0x0E); }

  float get_input_voltage() { return read_word(0x08) / 32.0f; }
  float get_input_current() { return read_word(0x0A) / 64.0f; }
  float get_input_power() { return read_word(0x0C); }
  float get_output_voltage() { return read_word(0x0E) / 256.0f; }
  float get_output_current() { return read_word(0x10) / 64.0f; }
  float get_output_power() { return read_word(0x12); }
  float get_temp1() { return read_word(0x1A) / 64.0f; }
  float get_temp2() { return read_word(0x1C) / 64.0f; }
  uint16_t get_fan_rpm() { return read_word(0x1E); }
  uint32_t get_run_time() { return read_word(0x30); }

  void set_fan_rpm(uint16_t rpm) { write_word(0x40, rpm); }

private:
  bool enable_checksum_;
  uint8_t csps_addr_;
  uint8_t rom_addr_;

  uint8_t read_rom(uint8_t data_addr);
  uint32_t read_word(uint8_t data_addr);
  void write_word(uint8_t data_addr, uint16_t data);
  uint8_t calculate_checksum(uint32_t data);
};