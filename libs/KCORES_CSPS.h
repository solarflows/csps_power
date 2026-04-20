/*!
 * @file KCORES_CSPS.h
 *
 * This is a library for the CSPS PMBUS
 * Written by AlphaArea
 *
 * GPL license, all text here must be included in any redistribution.
 *
 */

#ifndef KCORES_CSPS_H
#define KCORES_CSPS_H

#include <Arduino.h>
#include <Wire.h>

class CSPS
{
public:
  CSPS(byte CSPS_addr);
  CSPS(byte CSPS_addr, byte ROM_addr);
  CSPS(byte CSPS_addr, byte ROM_addr, bool ENABLE_CHECKSUM);

  String getROM(byte addr, byte len);

  //Spare Part No
  String getSPN()
  {
    return getROM(0x12, 0x0A);
  };

  //Manufacture Date
  String getMFG()
  {
    return getROM(0x1D, 0x08);
  };

  //Manufacturer
  String getMFR()
  {
    return getROM(0x2C, 0x05);
  };

  //Power Name
  String getName()
  {
    return getROM(0x32, 0x1A);
  };

  //Option Kit No
  String getOKN()
  {
    return getROM(0x4D, 0x0A);
  };

  //CT Date Codes
  String getCT()
  {
    return getROM(0x5B, 0x0E);
  };

  float getInputVoltage()
  {
    return (float)readCSPSword(0x08) / 32;
  };

  float getInputCurrent()
  {
    return (float)readCSPSword(0x0A) / 64;
  };

  float getInputPower()
  {
    return (float)readCSPSword(0x0C);
  };

  float getOutputVoltage()
  {
    return (float)readCSPSword(0x0E) / 256;
  };

  float getOutputCurrent()
  {
    return (float)readCSPSword(0x10) / 64;
  };

  float getOutputPower()
  {
    return (float)readCSPSword(0x12);
  };

  float getTemp1()
  {
    return (float)readCSPSword(0x1A) / 64;
  };

  float getTemp2()
  {
    return (float)readCSPSword(0x1C) / 64;
  };

  uint16_t getFanRPM()
  {
    return readCSPSword(0x1E);
  };

  uint32_t getRunTime()
  {
    return readCSPSword(0x30);
  };

void setFanRPM(uint16_t rpm) {
  if (rpm == 0) {
    // 移交控制权：清除PS Control寄存器的Fan1 System Control位(bit 6)
    uint16_t psControl = readCSPSword(0x3A);  // 读取当前PS Control值

    // 清除bit 6 (Fan1 System Control)
    psControl &= ~(1 << 6);

    // 写入修改后的值
    writeCSPSword(0x3A, psControl);

    // 可选：验证状态
    // uint16_t status = readCSPSword(0x02);
    // if (status & (1 << 6)) {
    //   Serial.println("Warning: Fan override still active!");
    // }
  } else {
    // 设置具体转速值
    writeCSPSword(0x3C, rpm);

    // 确保控制权在外部系统（设置PS Control的bit 6）
    uint16_t psControl = readCSPSword(0x3A);
    if (!(psControl & (1 << 6))) {
      psControl |= (1 << 6);  // 设置bit 6
      writeCSPSword(0x3A, psControl);
    }
  }
}

private:
  bool _CSPS_READ_CHECKSUM;
  byte _CSPS_addr;
  byte _ROM_addr;
  byte readROM(byte dataAddr);

  uint32_t readCSPSword(byte dataAddr);
  void writeCSPSword(byte dataAddr, unsigned int data);
};

#endif
