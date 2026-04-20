#include "csps_sensor.h"

KCoresCSPSSensor::KCoresCSPSSensor(uint8_t csps_addr, uint8_t rom_addr, bool enable_checksum, uint32_t update_interval)
  : PollingComponent(update_interval), ps_(csps_addr, rom_addr, enable_checksum) {}

void KCoresCSPSSensor::setup() {
  Wire.setClock(10000);  // 10kHz I2C
  ESP_LOGI("kcores_csps", "SPN: %s", ps_.get_spn().c_str());
  ESP_LOGI("kcores_csps", "MFG Date: %s", ps_.get_mfg().c_str());
  ESP_LOGI("kcores_csps", "Manufacturer: %s", ps_.get_mfr().c_str());
  ESP_LOGI("kcores_csps", "Name: %s", ps_.get_name().c_str());
  ESP_LOGI("kcores_csps", "OKN: %s", ps_.get_okn().c_str());
  ESP_LOGI("kcores_csps", "CT: %s", ps_.get_ct().c_str());
}

void KCoresCSPSSensor::update() {
  if (name_sensor) name_sensor->publish_state(ps_.get_name());
  if (ct_sensor) ct_sensor->publish_state(ps_.get_ct());
  if (fan_rpm_sensor) fan_rpm_sensor->publish_state(ps_.get_fan_rpm());
  if (temp1_sensor) temp1_sensor->publish_state(ps_.get_temp1());
  if (temp2_sensor) temp2_sensor->publish_state(ps_.get_temp2());
  if (output_power_sensor) output_power_sensor->publish_state(ps_.get_output_power());
  if (input_power_sensor) input_power_sensor->publish_state(ps_.get_input_power());
  if (output_current_sensor) output_current_sensor->publish_state(ps_.get_output_current());
  if (input_current_sensor) input_current_sensor->publish_state(ps_.get_input_current());
  if (output_voltage_sensor) output_voltage_sensor->publish_state(ps_.get_output_voltage());
  if (input_voltage_sensor) input_voltage_sensor->publish_state(ps_.get_input_voltage());
}
