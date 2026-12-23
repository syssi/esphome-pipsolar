#include "pipsolar_output.h"
#include <cmath>
#include "esphome/core/log.h"

// Fallback for ESPHome < 2026.10.0
#ifndef ESPHOME_LOG_TAG
#define ESPHOME_LOG_TAG(name, tag) static const char *const name = tag
#endif

namespace esphome::pi18 {

ESPHOME_LOG_TAG(TAG, "pi18.output");

void PipsolarOutput::write_state(float state) {
  if (std::find(this->possible_values_.begin(), this->possible_values_.end(), state) == this->possible_values_.end()) {
    ESP_LOGD(TAG, "Will not write %.1f: not in the list of allowed values", state);
    return;
  }
  if (this->charge_voltage_ != ChargeVoltage::NONE) {
    this->write_charge_voltage_(state);
    return;
  }
  char tmp[24];
  snprintf(tmp, sizeof(tmp), this->set_command_, static_cast<int>(lroundf(state)));
  ESP_LOGD(TAG, "Will write: %s out of value %.1f", tmp, state);
  this->parent_->queue_command(std::string(tmp));
}

void PipsolarOutput::write_charge_voltage_(float state) {
  const bool is_bulk = this->charge_voltage_ == ChargeVoltage::BULK_VOLTAGE;
  const char *name = is_bulk ? "bulk" : "float";
  esphome::optional<float> bulk_voltage = this->parent_->get_battery_bulk_voltage_setting();
  esphome::optional<float> float_voltage = this->parent_->get_battery_float_voltage_setting();
  if (is_bulk) {
    bulk_voltage = state;
  } else {
    float_voltage = state;
  }
  if (!bulk_voltage.has_value() || !float_voltage.has_value()) {
    ESP_LOGW(TAG, "Not setting the %s voltage: the other voltage is unknown until the first PIRI reply", name);
    return;
  }
  if (!this->parent_->set_charge_voltages(*bulk_voltage, *float_voltage)) {
    ESP_LOGW(TAG, "Not setting the %s voltage: %.1f / %.1f V doesn't fit the command", name, *bulk_voltage,
             *float_voltage);
    return;
  }
  ESP_LOGD(TAG, "Will write bulk voltage %.1f V, float voltage %.1f V", *bulk_voltage, *float_voltage);
}

}  // namespace esphome::pi18
