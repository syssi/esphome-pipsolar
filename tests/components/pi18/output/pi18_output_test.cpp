#include <gtest/gtest.h>
#include "../common.h"
#include "../frames_lv5048.h"
#include "esphome/components/pi18/output/pipsolar_output.h"

namespace esphome::pi18::testing {

// ── Charging currents ─────────────────────────────────────────────────────────

TEST(Pi18OutputTest, MaxChargingCurrentIsSentAsThreeDigits) {
  TestablePipsolar inv;
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_set_command("^S013MCHGC0,%03d");
  out.set_possible_values({60.0f});
  out.set_value(60.0f);
  EXPECT_EQ(inv.queued_command(0), "^S013MCHGC0,060");
}

TEST(Pi18OutputTest, MaxAcChargingCurrentIsNotTruncated) {
  TestablePipsolar inv;
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_set_command("^S014MUCHGC0,%03d");
  out.set_possible_values({2.0f});
  out.set_value(2.0f);
  EXPECT_EQ(inv.queued_command(0), "^S014MUCHGC0,002");
}

// ── Charge voltages ───────────────────────────────────────────────────────────
//
// ^S015MCHGV<bulk>,<float> always carries both voltages, in 0.1 V.
// LV5048_P007PIRI_BANANNAJOE reports bulk 55.4 V and float 54.0 V.

TEST(Pi18OutputTest, BulkVoltageKeepsTheCurrentFloatVoltage) {
  TestablePipsolar inv;
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_charge_voltage(ChargeVoltage::BULK_VOLTAGE);
  out.set_possible_values({56.4f});
  out.set_value(56.4f);
  EXPECT_EQ(inv.queued_command(0), "^S015MCHGV564,540");
}

TEST(Pi18OutputTest, FloatVoltageKeepsTheCurrentBulkVoltage) {
  TestablePipsolar inv;
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_charge_voltage(ChargeVoltage::FLOAT_VOLTAGE);
  out.set_possible_values({53.0f});
  out.set_value(53.0f);
  EXPECT_EQ(inv.queued_command(0), "^S015MCHGV554,530");
}

// The second write must not send the old bulk voltage back before the next PIRI reply
TEST(Pi18OutputTest, BulkThenFloatVoltageKeepsBothNewVoltages) {
  TestablePipsolar inv;
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  PipsolarOutput bulk, flt;
  bulk.set_parent(&inv);
  bulk.set_charge_voltage(ChargeVoltage::BULK_VOLTAGE);
  bulk.set_possible_values({56.4f});
  flt.set_parent(&inv);
  flt.set_charge_voltage(ChargeVoltage::FLOAT_VOLTAGE);
  flt.set_possible_values({53.0f});
  bulk.set_value(56.4f);
  flt.set_value(53.0f);
  EXPECT_EQ(inv.queued_command(0), "^S015MCHGV564,540");
  EXPECT_EQ(inv.queued_command(1), "^S015MCHGV564,530");
}

// Without a PIRI entity nothing else polls ^P007PIRI, and the voltage could never be set
TEST(Pi18OutputTest, ChargeVoltageOutputPollsPiri) {
  TestablePipsolar inv;
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_charge_voltage(ChargeVoltage::FLOAT_VOLTAGE);
  EXPECT_EQ(inv.polling_command(0), "^P007PIRI");
  EXPECT_EQ(inv.polling_command(1), "");
}

// A PIRI entity and both voltage outputs poll ^P007PIRI only once
TEST(Pi18OutputTest, ChargeVoltageOutputsDoNotPollPiriTwice) {
  TestablePipsolar inv;
  sensor::Sensor bulk_voltage;
  inv.set_battery_bulk_voltage(&bulk_voltage);
  PipsolarOutput bulk, flt;
  bulk.set_parent(&inv);
  bulk.set_charge_voltage(ChargeVoltage::BULK_VOLTAGE);
  flt.set_parent(&inv);
  flt.set_charge_voltage(ChargeVoltage::FLOAT_VOLTAGE);
  EXPECT_EQ(inv.polling_command(0), "^P007PIRI");
  EXPECT_EQ(inv.polling_command(1), "");
}

// The charging current commands don't depend on PIRI
TEST(Pi18OutputTest, ChargingCurrentOutputDoesNotPollPiri) {
  TestablePipsolar inv;
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_set_command("^S013MCHGC0,%03d");
  EXPECT_EQ(inv.polling_command(0), "");
}

TEST(Pi18OutputTest, ChargeVoltageWaitsForTheFirstPiriReply) {
  TestablePipsolar inv;
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_charge_voltage(ChargeVoltage::BULK_VOLTAGE);
  out.set_possible_values({56.4f});
  out.set_value(56.4f);
  EXPECT_EQ(inv.queued_command(0), "");
}

TEST(Pi18OutputTest, FailedPiriPollKeepsTheKnownVoltages) {
  TestablePipsolar inv;
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  inv.handle_poll_error_(POLLING_P007PIRI);
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_charge_voltage(ChargeVoltage::BULK_VOLTAGE);
  out.set_possible_values({56.4f});
  out.set_value(56.4f);
  EXPECT_EQ(inv.queued_command(0), "^S015MCHGV564,540");
}

TEST(Pi18OutputTest, VoltageThatDoesNotFitThreeDigitsIsNotSent) {
  TestablePipsolar inv;
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_charge_voltage(ChargeVoltage::BULK_VOLTAGE);
  out.set_possible_values({100.0f});
  out.set_value(100.0f);
  EXPECT_EQ(inv.queued_command(0), "");
}

TEST(Pi18OutputTest, ValueOutsideThePossibleValuesIsNotSent) {
  TestablePipsolar inv;
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  PipsolarOutput out;
  out.set_parent(&inv);
  out.set_charge_voltage(ChargeVoltage::BULK_VOLTAGE);
  out.set_possible_values({56.4f});
  out.set_value(57.0f);
  EXPECT_EQ(inv.queued_command(0), "");
}

}  // namespace esphome::pi18::testing
