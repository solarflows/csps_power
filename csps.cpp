#include "csps.h"
#include <Wire.h>

CSPS::CSPS(uint8_t csps_addr, uint8_t rom_addr, bool enable_checksum)
  : csps_addr_(csps_addr), rom_addr_(rom_addr), enable_checksum_(enable_checksum) {}

String CSPS::get_rom(uint8_t addr, uint8_t len) {
  String rec;
  for (uint8_t n = 0; n < len; n++) {
    rec.concat((char)read_rom(addr + n));
  }
  return rec;
}

uint8_t CSPS::read_rom(uint8_t data_addr) {
  uint8_t rec = 0x00;
  Wire.beginTransmission(rom_addr_);
  Wire.write(data_addr);
  Wire.endTransmission();
  Wire.requestFrom(rom_addr_, 1);
  if (Wire.available()) {
    rec = Wire.read();
  }
  return rec;
}

uint8_t CSPS::calculate_checksum(uint32_t data) {
  uint8_t cs = 0;
  cs += (data >> 16) & 0xFF;
  cs += (data >> 8) & 0xFF;
  cs += data & 0xFF;
  return (0x100 - cs) & 0xFF;
}

uint32_t CSPS::read_word(uint8_t data_addr) {
  uint8_t reg_cs = (0x100 - (data_addr + (csps_addr_ << 1))) & 0xFF;
  uint32_t rec = 0;

  Wire.beginTransmission(csps_addr_);
  Wire.write(data_addr);
  Wire.write(reg_cs);
  if (Wire.endTransmission() != 0) return 0;

  Wire.requestFrom(csps_addr_, 3);
  if (Wire.available() >= 3) {
    rec = Wire.read();
    rec |= Wire.read() << 8;
    rec |= Wire.read() << 16;

    if (enable_checksum_) {
      uint8_t cs = calculate_checksum(rec);
      if (cs != 0) {
        ESP_LOGE("kcores_csps", "Checksum error! Addr: 0x%02X, Calc: 0x%02X", data_addr, cs);
      }
      return rec & 0xFFFF;
    }
    return rec;
  }
  return 0;
}

void CSPS::write_word(uint8_t data_addr, uint16_t data) {
  uint8_t lsb = data & 0xFF;
  uint8_t msb = (data >> 8) & 0xFF;
  uint8_t cs = (csps_addr_ << 1) + data_addr + lsb + msb;
  uint8_t reg_cs = (0x100 - cs) & 0xFF;

  Wire.beginTransmission(csps_addr_);
  Wire.write(data_addr);
  Wire.write(lsb);
  Wire.write(msb);
  Wire.write(reg_cs);
  Wire.endTransmission();
}