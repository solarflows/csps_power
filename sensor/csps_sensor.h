#pragma once
#include "esphome.h"
#include "../csps.h"

class KCoresCSPSSensor : public PollingComponent {
public:
  KCoresCSPSSensor(uint8_t csps_addr, uint8_t rom_addr, bool enable_checksum, uint32_t update_interval);

  void setup() override;
  void update() override;
  void set_fan_rpm(uint16_t rpm) { ps_.set_fan_rpm(rpm); }

  // Sensors
  sensor::Sensor *fan_rpm_sensor{nullptr};
  sensor::Sensor *temp1_sensor{nullptr};
  sensor::Sensor *temp2_sensor{nullptr};
  sensor::Sensor *input_power_sensor{nullptr};
  sensor::Sensor *output_power_sensor{nullptr};
  sensor::Sensor *input_current_sensor{nullptr};
  sensor::Sensor *output_current_sensor{nullptr};
  sensor::Sensor *input_voltage_sensor{nullptr};
  sensor::Sensor *output_voltage_sensor{nullptr};
  text_sensor::TextSensor *name_sensor{nullptr};
  text_sensor::TextSensor *ct_sensor{nullptr};

private:
  CSPS ps_;
};