#include <gtest/gtest.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>
#include "common.h"
#include "esphome/components/pi18/pipsolar_select.h"
#include "frames_lv5048.h"

namespace esphome::pi18::testing {

// ── P005GS ────────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, P005gsGridMeasurements) {
  TestablePipsolar inv;
  sensor::Sensor grid_v, grid_hz;
  inv.set_grid_voltage(&grid_v);
  inv.set_grid_frequency(&grid_hz);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_NEAR(grid_v.state, 231.2f, 0.01f);
  EXPECT_NEAR(grid_hz.state, 50.0f, 0.01f);
}

TEST(Pi18Lv5048Test, P005gsOutputZeroInStandby) {
  TestablePipsolar inv;
  sensor::Sensor out_v, out_hz, apparent, active, load_pct;
  inv.set_ac_output_voltage(&out_v);
  inv.set_ac_output_frequency(&out_hz);
  inv.set_ac_output_apparent_power(&apparent);
  inv.set_ac_output_active_power(&active);
  inv.set_output_load_percent(&load_pct);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_FLOAT_EQ(out_v.state, 0.0f);
  EXPECT_FLOAT_EQ(out_hz.state, 0.0f);
  EXPECT_FLOAT_EQ(apparent.state, 0.0f);
  EXPECT_FLOAT_EQ(active.state, 0.0f);
  EXPECT_FLOAT_EQ(load_pct.state, 0.0f);
}

TEST(Pi18Lv5048Test, P005gsBatteryCharging) {
  TestablePipsolar inv;
  sensor::Sensor bat_v, chg_a, cap_pct, heat;
  inv.set_battery_voltage(&bat_v);
  inv.set_battery_charging_current(&chg_a);
  inv.set_battery_capacity_percent(&cap_pct);
  inv.set_inverter_heat_sink_temperature(&heat);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_NEAR(bat_v.state, 51.8f, 0.01f);
  EXPECT_FLOAT_EQ(chg_a.state, 4.0f);
  EXPECT_FLOAT_EQ(cap_pct.state, 36.0f);
  EXPECT_FLOAT_EQ(heat.state, 27.0f);
}

TEST(Pi18Lv5048Test, P005gsBatteryDischargeCurrentNegated) {
  TestablePipsolar inv;
  sensor::Sensor dis_a;
  inv.set_battery_discharge_current(&dis_a);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_FLOAT_EQ(dis_a.state, 0.0f);
}

TEST(Pi18Lv5048Test, P005gsPvInputStandby) {
  TestablePipsolar inv;
  sensor::Sensor pv1_pwr, pv1_v, pv2_pwr, pv2_v;
  inv.set_pv1_input_power(&pv1_pwr);
  inv.set_pv1_input_voltage(&pv1_v);
  inv.set_pv2_input_power(&pv2_pwr);
  inv.set_pv2_input_voltage(&pv2_v);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_NEAR(pv1_pwr.state, 302.0f, 0.1f);
  EXPECT_NEAR(pv1_v.state, 243.8f, 0.01f);
  EXPECT_NEAR(pv2_pwr.state, 0.0f, 0.1f);
  EXPECT_NEAR(pv2_v.state, 0.0f, 0.01f);
}

TEST(Pi18Lv5048Test, P005gsMpptChargerStatus) {
  TestablePipsolar inv;
  text_sensor::TextSensor mppt1, mppt2;
  inv.set_mppt1_charger_status(&mppt1);
  inv.set_mppt2_charger_status(&mppt2);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_STREQ(mppt1.state.c_str(), "charging");
  EXPECT_STREQ(mppt2.state.c_str(), "abnormal");
}

TEST(Pi18Lv5048Test, P005gsLoadConnection) {
  TestablePipsolar inv;
  text_sensor::TextSensor load;
  inv.set_load_connection(&load);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_STREQ(load.state.c_str(), "disconnect");

  TestablePipsolar inv2;
  text_sensor::TextSensor load2;
  inv2.set_load_connection(&load2);
  inv2.handle_p005gs_(LV5048_P005GS_ACTIVE);
  EXPECT_STREQ(load2.state.c_str(), "connect");
}

TEST(Pi18Lv5048Test, P005gsBatteryPowerDirection) {
  TestablePipsolar inv;
  text_sensor::TextSensor bat_dir;
  inv.set_battery_power_direction(&bat_dir);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_STREQ(bat_dir.state.c_str(), "charge");
}

TEST(Pi18Lv5048Test, P005gsDcAcPowerDirection) {
  TestablePipsolar inv;
  text_sensor::TextSensor dc_ac;
  inv.set_dc_ac_power_direction(&dc_ac);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_STREQ(dc_ac.state.c_str(), "DC-AC");
}

TEST(Pi18Lv5048Test, P005gsLinePowerDirection) {
  TestablePipsolar inv;
  text_sensor::TextSensor line;
  inv.set_line_power_direction(&line);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_STREQ(line.state.c_str(), "output");
}

TEST(Pi18Lv5048Test, P005gsAcOutputFrequencyActive) {
  TestablePipsolar inv;
  sensor::Sensor out_hz;
  inv.set_ac_output_frequency(&out_hz);
  inv.handle_p005gs_(LV5048_P005GS_ACTIVE);
  EXPECT_NEAR(out_hz.state, 49.9f, 0.01f);
}

TEST(Pi18Lv5048Test, P005gsZeroFieldsInStandby) {
  TestablePipsolar inv;
  sensor::Sensor bat_scc, bat_scc2, mppt1_temp, mppt2_temp, pv2_pwr, pv2_v;
  binary_sensor::BinarySensor config_state;
  inv.set_battery_voltage_scc(&bat_scc);
  inv.set_battery_voltage_scc2(&bat_scc2);
  inv.set_mppt1_charger_temperature(&mppt1_temp);
  inv.set_mppt2_charger_temperature(&mppt2_temp);
  inv.set_pv2_input_power(&pv2_pwr);
  inv.set_pv2_input_voltage(&pv2_v);
  inv.set_setting_value_configuration_state(&config_state);
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  EXPECT_FLOAT_EQ(bat_scc.state, 0.0f);
  EXPECT_FLOAT_EQ(bat_scc2.state, 0.0f);
  EXPECT_FLOAT_EQ(mppt1_temp.state, 0.0f);
  EXPECT_FLOAT_EQ(mppt2_temp.state, 0.0f);
  EXPECT_FLOAT_EQ(pv2_pwr.state, 0.0f);
  EXPECT_FLOAT_EQ(pv2_v.state, 0.0f);
  EXPECT_FALSE(config_state.state);
}

TEST(Pi18Lv5048Test, P005gsActiveLoadBeckoPopov) {
  TestablePipsolar inv;
  sensor::Sensor grid_v, out_v, apparent, active, load_pct, bat_v, chg_a, cap_pct;
  inv.set_grid_voltage(&grid_v);
  inv.set_ac_output_voltage(&out_v);
  inv.set_ac_output_apparent_power(&apparent);
  inv.set_ac_output_active_power(&active);
  inv.set_output_load_percent(&load_pct);
  inv.set_battery_voltage(&bat_v);
  inv.set_battery_charging_current(&chg_a);
  inv.set_battery_capacity_percent(&cap_pct);
  inv.handle_p005gs_(LV5048_P005GS_ACTIVE);
  EXPECT_NEAR(grid_v.state, 242.2f, 0.01f);
  EXPECT_NEAR(out_v.state, 230.5f, 0.01f);
  EXPECT_FLOAT_EQ(apparent.state, 1475.0f);
  EXPECT_FLOAT_EQ(active.state, 1458.0f);
  EXPECT_FLOAT_EQ(load_pct.state, 26.0f);
  EXPECT_NEAR(bat_v.state, 52.6f, 0.01f);
  EXPECT_FLOAT_EQ(chg_a.state, 7.0f);
  EXPECT_FLOAT_EQ(cap_pct.state, 84.0f);
}

TEST(Pi18Lv5048Test, P005gsChargingCycleValues) {
  TestablePipsolar inv;
  sensor::Sensor bat_v, chg_a, cap_pct, pv1_pwr, pv1_v;
  inv.set_battery_voltage(&bat_v);
  inv.set_battery_charging_current(&chg_a);
  inv.set_battery_capacity_percent(&cap_pct);
  inv.set_pv1_input_power(&pv1_pwr);
  inv.set_pv1_input_voltage(&pv1_v);
  inv.handle_p005gs_(LV5048_P005GS_CHARGING);
  EXPECT_NEAR(bat_v.state, 52.2f, 0.01f);
  EXPECT_FLOAT_EQ(chg_a.state, 9.0f);
  EXPECT_FLOAT_EQ(cap_pct.state, 40.0f);
  EXPECT_NEAR(pv1_pwr.state, 557.0f, 0.1f);
  EXPECT_NEAR(pv1_v.state, 243.6f, 0.01f);
}

// ── P007PIRI ──────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, P007piriRatedVoltagesAndCurrents) {
  TestablePipsolar inv;
  sensor::Sensor grid_v, grid_a, out_v, out_hz, out_a, apparent, active;
  inv.set_grid_rating_voltage(&grid_v);
  inv.set_grid_rating_current(&grid_a);
  inv.set_ac_output_rating_voltage(&out_v);
  inv.set_ac_output_rating_frequency(&out_hz);
  inv.set_ac_output_rating_current(&out_a);
  inv.set_ac_output_rating_apparent_power(&apparent);
  inv.set_ac_output_rating_active_power(&active);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  EXPECT_NEAR(grid_v.state, 230.0f, 0.01f);
  EXPECT_NEAR(grid_a.state, 24.3f, 0.01f);
  EXPECT_NEAR(out_v.state, 230.0f, 0.01f);
  EXPECT_NEAR(out_hz.state, 50.0f, 0.01f);
  EXPECT_NEAR(out_a.state, 24.3f, 0.01f);
  EXPECT_FLOAT_EQ(apparent.state, 5600.0f);
  EXPECT_FLOAT_EQ(active.state, 5600.0f);
}

TEST(Pi18Lv5048Test, P007piriBatteryVoltagesBanannaJoe) {
  TestablePipsolar inv;
  sensor::Sensor rating_v, recharge_v, redischarge_v, under_v, bulk_v, float_v;
  inv.set_battery_rating_voltage(&rating_v);
  inv.set_battery_recharge_voltage(&recharge_v);
  inv.set_battery_redischarge_voltage(&redischarge_v);
  inv.set_battery_under_voltage(&under_v);
  inv.set_battery_bulk_voltage(&bulk_v);
  inv.set_battery_float_voltage(&float_v);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  EXPECT_NEAR(rating_v.state, 48.0f, 0.01f);
  EXPECT_NEAR(recharge_v.state, 50.0f, 0.01f);
  EXPECT_NEAR(redischarge_v.state, 52.0f, 0.01f);
  EXPECT_NEAR(under_v.state, 48.0f, 0.01f);
  EXPECT_NEAR(bulk_v.state, 55.4f, 0.01f);
  EXPECT_NEAR(float_v.state, 54.0f, 0.01f);
}

TEST(Pi18Lv5048Test, P007piriChargingCurrentsBanannaJoe) {
  TestablePipsolar inv;
  sensor::Sensor max_ac_chg, max_chg;
  inv.set_current_max_ac_charging_current(&max_ac_chg);
  inv.set_current_max_charging_current(&max_chg);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  EXPECT_FLOAT_EQ(max_ac_chg.state, 10.0f);
  EXPECT_FLOAT_EQ(max_chg.state, 60.0f);
}

TEST(Pi18Lv5048Test, P007piriSourcePrioritiesBanannaJoe) {
  TestablePipsolar inv;
  sensor::Sensor out_prio, chg_prio;
  inv.set_output_source_priority(&out_prio);
  inv.set_charger_source_priority(&chg_prio);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  EXPECT_FLOAT_EQ(out_prio.state, 0.0f);  // 0=utility
  EXPECT_FLOAT_EQ(chg_prio.state, 2.0f);  // 2=only solar
}

// Charger source priority codes in ^P007PIRI (PI18 protocol): 0 = solar first,
// 1 = solar and utility, 2 = only solar. The switches send ^S009PCP0,0/1/2 and
// must report the same codes back.
class ChargerPrioritySwitch : public switch_::Switch {
 protected:
  void write_state(bool state) override {}
};

// BanannaJoe's frame with the charger source priority field (19) set to 0 and 1
static const char PIRI_CHARGER_SOLAR_FIRST[] =
    "^D0892300,243,2300,500,243,5600,5600,480,500,520,480,554,540,2,010,060,0,0,0,9,1,0,0,0,1,00";
static const char PIRI_CHARGER_SOLAR_AND_UTILITY[] =
    "^D0892300,243,2300,500,243,5600,5600,480,500,520,480,554,540,2,010,060,0,0,1,9,1,0,0,0,1,00";

TEST(Pi18Lv5048Test, P007piriChargerPrioritySwitchesMatchProtocolCodes) {
  struct Case {
    const char *frame;
    bool solar_first;
    bool solar_and_utility;
    bool only_solar;
  };
  const Case cases[] = {
      {PIRI_CHARGER_SOLAR_FIRST, true, false, false},
      {PIRI_CHARGER_SOLAR_AND_UTILITY, false, true, false},
      {LV5048_P007PIRI_BANANNAJOE, false, false, true},
  };
  for (const auto &c : cases) {
    TestablePipsolar inv;
    ChargerPrioritySwitch solar_first, utility, only_solar;
    inv.set_charger_source_priority_solarfirst_switch(&solar_first);
    inv.set_charger_source_priority_utility_switch(&utility);
    inv.set_charger_source_priority_solaronly_switch(&only_solar);
    inv.handle_p007piri_(c.frame);
    EXPECT_EQ(solar_first.state, c.solar_first) << c.frame;
    EXPECT_EQ(utility.state, c.solar_and_utility) << c.frame;
    EXPECT_EQ(only_solar.state, c.only_solar) << c.frame;
  }
}

TEST(Pi18Lv5048Test, P007piriUntestedFieldsBanannaJoe) {
  TestablePipsolar inv;
  sensor::Sensor bat_type, par_max, machine, topo, out_mode, solar_prio, mppt_str;
  inv.set_battery_type(&bat_type);
  inv.set_parallel_max_num(&par_max);
  inv.set_machine_type(&machine);
  inv.set_topology(&topo);
  inv.set_output_mode(&out_mode);
  inv.set_solar_power_priority(&solar_prio);
  inv.set_mppt_string(&mppt_str);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  EXPECT_FLOAT_EQ(bat_type.state, 2.0f);
  EXPECT_FLOAT_EQ(par_max.state, 9.0f);
  EXPECT_FLOAT_EQ(machine.state, 1.0f);
  EXPECT_FLOAT_EQ(topo.state, 0.0f);
  EXPECT_FLOAT_EQ(out_mode.state, 0.0f);
  EXPECT_FLOAT_EQ(solar_prio.state, 0.0f);
  EXPECT_FLOAT_EQ(mppt_str.state, 1.0f);
}

TEST(Pi18Lv5048Test, P007piriUntestedFieldsBeckoPopov) {
  TestablePipsolar inv;
  sensor::Sensor bat_type, machine, input_range, out_prio, out_mode, mppt_str, max_ac_chg;
  inv.set_battery_type(&bat_type);
  inv.set_machine_type(&machine);
  inv.set_input_voltage_range(&input_range);
  inv.set_output_source_priority(&out_prio);
  inv.set_output_mode(&out_mode);
  inv.set_mppt_string(&mppt_str);
  inv.set_current_max_ac_charging_current(&max_ac_chg);
  inv.handle_p007piri_(LV5048_P007PIRI_BECKOPOPOV);
  EXPECT_FLOAT_EQ(bat_type.state, 2.0f);
  EXPECT_FLOAT_EQ(machine.state, 0.0f);
  EXPECT_FLOAT_EQ(input_range.state, 1.0f);
  EXPECT_FLOAT_EQ(out_prio.state, 1.0f);
  EXPECT_FLOAT_EQ(out_mode.state, 1.0f);
  EXPECT_FLOAT_EQ(mppt_str.state, 1.0f);
  EXPECT_FLOAT_EQ(max_ac_chg.state, 30.0f);
}

TEST(Pi18Lv5048Test, P007piriBatteryVoltagesBeckoPopov) {
  TestablePipsolar inv;
  sensor::Sensor bulk_v, float_v, max_chg;
  inv.set_battery_bulk_voltage(&bulk_v);
  inv.set_battery_float_voltage(&float_v);
  inv.set_current_max_charging_current(&max_chg);
  inv.handle_p007piri_(LV5048_P007PIRI_BECKOPOPOV);
  EXPECT_NEAR(bulk_v.state, 55.5f, 0.01f);
  EXPECT_NEAR(float_v.state, 54.4f, 0.01f);
  EXPECT_FLOAT_EQ(max_chg.state, 90.0f);
}

// ── P006MOD ───────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, P006modBatteryMode) {
  TestablePipsolar inv;
  text_sensor::TextSensor mode;
  sensor::Sensor mode_id;
  inv.set_device_mode(&mode);
  inv.set_device_mode_id(&mode_id);
  inv.handle_p006mod_(LV5048_P006MOD_BATTERY);
  EXPECT_STREQ(mode.state.c_str(), "Battery mode");
  EXPECT_EQ(mode_id.state, 3);
}

TEST(Pi18Lv5048Test, P006modHybridMode) {
  TestablePipsolar inv;
  text_sensor::TextSensor mode;
  sensor::Sensor mode_id;
  inv.set_device_mode(&mode);
  inv.set_device_mode_id(&mode_id);
  inv.handle_p006mod_(LV5048_P006MOD_HYBRID);
  EXPECT_STREQ(mode.state.c_str(), "Hybrid mode");
  EXPECT_EQ(mode_id.state, 5);
}

TEST(Pi18Lv5048Test, P006modPowerOnMode) {
  TestablePipsolar inv;
  text_sensor::TextSensor mode;
  sensor::Sensor mode_id;
  inv.set_device_mode(&mode);
  inv.set_device_mode_id(&mode_id);
  inv.handle_p006mod_(LV2424_P006MOD_POWER_ON);
  EXPECT_STREQ(mode.state.c_str(), "Power on mode");
  EXPECT_EQ(mode_id.state, 0);
}

TEST(Pi18Lv5048Test, P006modChargeMode) {
  TestablePipsolar inv;
  text_sensor::TextSensor mode;
  inv.set_device_mode(&mode);
  inv.handle_p006mod_(P006MOD_CHARGE);
  EXPECT_STREQ(mode.state.c_str(), "Charge mode");
}

TEST(Pi18Lv5048Test, P006modUnnamedModeReplacesThePreviousName) {
  TestablePipsolar inv;
  text_sensor::TextSensor mode;
  sensor::Sensor mode_id;
  inv.set_device_mode(&mode);
  inv.set_device_mode_id(&mode_id);
  inv.handle_p006mod_(LV5048_P006MOD_BATTERY);
  inv.handle_p006mod_(LV2424_P006MOD_POWERING_OFF);
  EXPECT_STREQ(mode.state.c_str(), "Unknown mode");
  EXPECT_EQ(mode_id.state, 7);
}

// The mode is one field of two digits; the first one is not just padding
TEST(Pi18Lv5048Test, P006modReadsBothDigits) {
  TestablePipsolar inv;
  text_sensor::TextSensor mode;
  sensor::Sensor mode_id;
  inv.set_device_mode(&mode);
  inv.set_device_mode_id(&mode_id);
  inv.handle_p006mod_("^D00510");
  EXPECT_STREQ(mode.state.c_str(), "Unknown mode");
  EXPECT_EQ(mode_id.state, 10);
}

// Like a failed poll: the mode id is cleared and the name is kept
TEST(Pi18Lv5048Test, P006modWithoutANumberClearsTheModeIdAndKeepsTheName) {
  for (const char *answer : {"^D005", "^D0050X"}) {
    TestablePipsolar inv;
    text_sensor::TextSensor mode;
    sensor::Sensor mode_id;
    inv.set_device_mode(&mode);
    inv.set_device_mode_id(&mode_id);
    inv.handle_p006mod_(LV5048_P006MOD_BATTERY);
    inv.handle_p006mod_(answer);
    EXPECT_TRUE(std::isnan(mode_id.state)) << answer;
    EXPECT_STREQ(mode.state.c_str(), "Battery mode") << answer;
  }
}

// ── P007FLAG ──────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, P007flagEnabledFlags) {
  TestablePipsolar inv;
  binary_sensor::BinarySensor buzzer, bypass, lcd;
  binary_sensor::BinarySensor backlight, fault_rec;
  inv.set_silence_buzzer_open_buzzer(&buzzer);
  inv.set_overload_bypass_function(&bypass);
  inv.set_lcd_escape_to_default(&lcd);
  inv.set_backlight_on(&backlight);
  inv.set_fault_code_record(&fault_rec);
  inv.handle_p007flag_(LV5048_P007FLAG);
  EXPECT_TRUE(buzzer.state);
  EXPECT_TRUE(bypass.state);
  EXPECT_TRUE(lcd.state);
  EXPECT_TRUE(backlight.state);
  EXPECT_TRUE(fault_rec.state);
}

TEST(Pi18Lv5048Test, P007flagDisabledFlags) {
  TestablePipsolar inv;
  binary_sensor::BinarySensor overload_restart, over_temp, alarm, power_save;
  inv.set_overload_restart_function(&overload_restart);
  inv.set_over_temperature_restart_function(&over_temp);
  inv.set_alarm_on_when_primary_source_interrupt(&alarm);
  inv.set_power_saving(&power_save);
  inv.handle_p007flag_(LV5048_P007FLAG);
  EXPECT_FALSE(overload_restart.state);
  EXPECT_FALSE(over_temp.state);
  EXPECT_FALSE(alarm.state);
  EXPECT_FALSE(power_save.state);
}

TEST(Pi18Lv5048Test, P007flagUpdatesFlagSwitches) {
  TestablePipsolar inv;
  TestSwitch buzzer, bypass, lcd, overload_restart, over_temp, backlight, alarm, fault_rec;
  inv.set_silence_buzzer_open_buzzer_switch(&buzzer);
  inv.set_overload_bypass_function_switch(&bypass);
  inv.set_lcd_escape_to_default_switch(&lcd);
  inv.set_overload_restart_function_switch(&overload_restart);
  inv.set_over_temperature_restart_function_switch(&over_temp);
  inv.set_backlight_on_switch(&backlight);
  inv.set_alarm_on_when_primary_source_interrupt_switch(&alarm);
  inv.set_fault_code_record_switch(&fault_rec);

  inv.handle_p007flag_(LV5048_P007FLAG);  // 1,1,1,0,0,1,0,1,0
  EXPECT_TRUE(buzzer.state);
  EXPECT_TRUE(bypass.state);
  EXPECT_TRUE(lcd.state);
  EXPECT_FALSE(overload_restart.state);
  EXPECT_FALSE(over_temp.state);
  EXPECT_TRUE(backlight.state);
  EXPECT_FALSE(alarm.state);
  EXPECT_TRUE(fault_rec.state);

  inv.handle_p007flag_("^D0200,0,0,1,1,0,1,0,1");  // every flag inverted
  EXPECT_FALSE(buzzer.state);
  EXPECT_FALSE(bypass.state);
  EXPECT_FALSE(lcd.state);
  EXPECT_TRUE(overload_restart.state);
  EXPECT_TRUE(over_temp.state);
  EXPECT_FALSE(backlight.state);
  EXPECT_TRUE(alarm.state);
  EXPECT_FALSE(fault_rec.state);
}

// ── P006FWS ───────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, P006fwsEepromWarningActive) {
  TestablePipsolar inv;
  binary_sensor::BinarySensor eeprom;
  sensor::Sensor fault_code;
  inv.set_warning_eeprom_failed(&eeprom);
  inv.set_fault_code(&fault_code);
  inv.handle_p006fws_(LV5048_P006FWS_EEPROM_WARN);
  EXPECT_TRUE(eeprom.state);
  EXPECT_FLOAT_EQ(fault_code.state, 0.0f);
}

TEST(Pi18Lv5048Test, P006fwsAllOtherWarningsClear) {
  TestablePipsolar inv;
  binary_sensor::BinarySensor line_fail, output_short, over_temp, fan_lock;
  binary_sensor::BinarySensor bat_high, bat_low, bat_shutdown, overload;
  binary_sensor::BinarySensor power_limit, pv1_high, pv2_high;
  binary_sensor::BinarySensor mppt1_ovld, mppt2_ovld, scc1_low, scc2_low;
  inv.set_warning_line_fail(&line_fail);
  inv.set_warning_output_circuit_short(&output_short);
  inv.set_warning_over_temperature(&over_temp);
  inv.set_warning_fan_lock(&fan_lock);
  inv.set_warning_battery_voltage_high(&bat_high);
  inv.set_warning_battery_low_alarm(&bat_low);
  inv.set_warning_battery_under_shutdown(&bat_shutdown);
  inv.set_warning_over_load(&overload);
  inv.set_warning_power_limit(&power_limit);
  inv.set_warning_pv1_voltage_high(&pv1_high);
  inv.set_warning_pv2_voltage_high(&pv2_high);
  inv.set_warning_mppt1_overload(&mppt1_ovld);
  inv.set_warning_mppt2_overload(&mppt2_ovld);
  inv.set_warning_scc1_battery_too_low_to_charge(&scc1_low);
  inv.set_warning_scc2_battery_too_low_to_charge(&scc2_low);
  inv.handle_p006fws_(LV5048_P006FWS_EEPROM_WARN);
  EXPECT_FALSE(line_fail.state);
  EXPECT_FALSE(output_short.state);
  EXPECT_FALSE(over_temp.state);
  EXPECT_FALSE(fan_lock.state);
  EXPECT_FALSE(bat_high.state);
  EXPECT_FALSE(bat_low.state);
  EXPECT_FALSE(bat_shutdown.state);
  EXPECT_FALSE(overload.state);
  EXPECT_FALSE(power_limit.state);
  EXPECT_FALSE(pv1_high.state);
  EXPECT_FALSE(pv2_high.state);
  EXPECT_FALSE(mppt1_ovld.state);
  EXPECT_FALSE(mppt2_ovld.state);
  EXPECT_FALSE(scc1_low.state);
  EXPECT_FALSE(scc2_low.state);
}

TEST(Pi18Lv5048Test, P006fwsMultiFaultNonZeroFaultCode) {
  TestablePipsolar inv;
  sensor::Sensor fault_code;
  inv.set_fault_code(&fault_code);
  inv.handle_p006fws_(LV5048_P006FWS_MULTI_FAULT);
  EXPECT_FLOAT_EQ(fault_code.state, 5.0f);
}

TEST(Pi18Lv5048Test, P006fwsMultiFaultWarningsTrue) {
  TestablePipsolar inv;
  binary_sensor::BinarySensor line_fail, output_short, over_temp, fan_lock, bat_high;
  binary_sensor::BinarySensor bat_low, bat_shutdown, overload;
  inv.set_warning_line_fail(&line_fail);
  inv.set_warning_output_circuit_short(&output_short);
  inv.set_warning_over_temperature(&over_temp);
  inv.set_warning_fan_lock(&fan_lock);
  inv.set_warning_battery_voltage_high(&bat_high);
  inv.set_warning_battery_low_alarm(&bat_low);
  inv.set_warning_battery_under_shutdown(&bat_shutdown);
  inv.set_warning_over_load(&overload);
  inv.handle_p006fws_(LV5048_P006FWS_MULTI_FAULT);
  EXPECT_TRUE(line_fail.state);
  EXPECT_TRUE(output_short.state);
  EXPECT_TRUE(over_temp.state);
  EXPECT_TRUE(fan_lock.state);
  EXPECT_TRUE(bat_high.state);
  EXPECT_FALSE(bat_low.state);
  EXPECT_FALSE(bat_shutdown.state);
  EXPECT_FALSE(overload.state);
}

// ── P005ET ────────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, P005etBeckoPopovTotalEnergy) {
  TestablePipsolar inv;
  sensor::Sensor energy;
  inv.set_total_generated_energy(&energy);
  inv.handle_p005et_(LV5048_P005ET_BECKOPOPOV);
  EXPECT_FLOAT_EQ(energy.state, 802946.0f);
}

TEST(Pi18Lv5048Test, P005etBanannaJoeTotalEnergy) {
  TestablePipsolar inv;
  sensor::Sensor energy;
  inv.set_total_generated_energy(&energy);
  inv.handle_p005et_(LV5048_P005ET_BANANNAJOE);
  EXPECT_FLOAT_EQ(energy.state, 320400.0f);
}

// ── P007PGS0 ──────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, P007pgs0TotalApparentAndActivePower) {
  TestablePipsolar inv;
  sensor::Sensor apparent, active;
  inv.set_total_ac_output_apparent_power(&apparent);
  inv.set_total_ac_output_active_power(&active);
  inv.handle_p007pgs0_(LV5048_P007PGS0_ACTIVE);
  EXPECT_FLOAT_EQ(apparent.state, 12338.0f);
  EXPECT_FLOAT_EQ(active.state, 12336.0f);
}

TEST(Pi18Lv5048Test, P007pgs0TotalLoadAndChargingCurrent) {
  TestablePipsolar inv;
  sensor::Sensor load_pct, chg_a;
  inv.set_total_output_load_percent(&load_pct);
  inv.set_total_battery_charging_current(&chg_a);
  inv.handle_p007pgs0_(LV5048_P007PGS0_ACTIVE);
  EXPECT_FLOAT_EQ(load_pct.state, 0.0f);
  EXPECT_FLOAT_EQ(chg_a.state, 337.0f);
}

// ── Command answers (ACK, NAK) ────────────────────────────────────────────────

// Answer of an LVX6048-class PI18 inverter to ^S018DAT…, see jblance/mpp-solar discussion #344
static const char PI18_RAW_COMMAND_ACK[] = "^1\x0B\xC2\r";

TEST(Pi18Lv5048Test, CaretOneCommandAnswerIsAck) {
  TestablePipsolar inv;
  inv.receive(PI18_RAW_COMMAND_ACK);
  ASSERT_TRUE(inv.check_incoming_crc_());
  EXPECT_TRUE(inv.is_command_ack_());
}

TEST(Pi18Lv5048Test, CaretZeroCommandAnswerIsNotAck) {
  TestablePipsolar inv;
  inv.receive(LV5048_RAW_REFUSED);
  ASSERT_TRUE(inv.check_incoming_crc_());
  EXPECT_FALSE(inv.is_command_ack_());
}

TEST(Pi18Lv5048Test, ParenAckCommandAnswerIsAck) {
  TestablePipsolar inv;
  inv.receive("(ACK9 \r");
  ASSERT_TRUE(inv.check_incoming_crc_());
  EXPECT_TRUE(inv.is_command_ack_());
}

TEST(Pi18Lv5048Test, ParenNakCommandAnswerIsNotAck) {
  TestablePipsolar inv;
  inv.receive(LV5048_RAW_NAK);
  ASSERT_TRUE(inv.check_incoming_crc_());
  EXPECT_FALSE(inv.is_command_ack_());
}

// ── Poll errors (timeout, NAK, CRC mismatch) ──────────────────────────────────
//
// A failed poll is decoded as an empty message. Missing fields must not be
// reported as 0: numeric sensors and binary sensors become unknown, entities
// that cannot be invalidated (text sensors, switches, selects) keep their state.

TEST(Pi18Lv5048Test, P005gsPollErrorInventsNoStates) {
  TestablePipsolar inv;
  sensor::Sensor grid_v;
  binary_sensor::BinarySensor config_state;
  text_sensor::TextSensor mppt1, mppt2, load, bat_dir, dc_ac, line;
  inv.set_grid_voltage(&grid_v);
  inv.set_setting_value_configuration_state(&config_state);
  inv.set_mppt1_charger_status(&mppt1);
  inv.set_mppt2_charger_status(&mppt2);
  inv.set_load_connection(&load);
  inv.set_battery_power_direction(&bat_dir);
  inv.set_dc_ac_power_direction(&dc_ac);
  inv.set_line_power_direction(&line);
  inv.handle_poll_error_(POLLING_P005GS);
  EXPECT_TRUE(std::isnan(grid_v.state));
  EXPECT_FALSE(config_state.has_state());
  EXPECT_FALSE(mppt1.has_state());
  EXPECT_FALSE(mppt2.has_state());
  EXPECT_FALSE(load.has_state());
  EXPECT_FALSE(bat_dir.has_state());
  EXPECT_FALSE(dc_ac.has_state());
  EXPECT_FALSE(line.has_state());
}

TEST(Pi18Lv5048Test, P005gsPollErrorKeepsLastTextStates) {
  TestablePipsolar inv;
  binary_sensor::BinarySensor config_state;
  text_sensor::TextSensor mppt1, load, bat_dir, dc_ac;
  inv.set_setting_value_configuration_state(&config_state);
  inv.set_mppt1_charger_status(&mppt1);
  inv.set_load_connection(&load);
  inv.set_battery_power_direction(&bat_dir);
  inv.set_dc_ac_power_direction(&dc_ac);
  inv.handle_p005gs_(LV5048_P005GS_ACTIVE);
  inv.handle_poll_error_(POLLING_P005GS);
  EXPECT_FALSE(config_state.has_state());
  EXPECT_STREQ(mppt1.state.c_str(), "charging");
  EXPECT_STREQ(load.state.c_str(), "connect");
  EXPECT_STREQ(bat_dir.state.c_str(), "charge");
  EXPECT_STREQ(dc_ac.state.c_str(), "DC-AC");
}

TEST(Pi18Lv5048Test, P006modPollErrorClearsTheModeIdAndKeepsTheName) {
  TestablePipsolar inv;
  text_sensor::TextSensor mode;
  sensor::Sensor mode_id;
  inv.set_device_mode(&mode);
  inv.set_device_mode_id(&mode_id);
  inv.handle_p006mod_(LV5048_P006MOD_BATTERY);
  inv.handle_poll_error_(POLLING_P006MOD);
  EXPECT_TRUE(std::isnan(mode_id.state));
  EXPECT_STREQ(mode.state.c_str(), "Battery mode");
}

TEST(Pi18Lv5048Test, P007piriPollErrorInventsNoStates) {
  TestablePipsolar inv;
  sensor::Sensor under_v, bat_type, max_ac_chg, chg_prio;
  TestSwitch solarfirst, utility, solaronly;
  inv.set_battery_under_voltage(&under_v);
  inv.set_battery_type(&bat_type);
  inv.set_current_max_ac_charging_current(&max_ac_chg);
  inv.set_charger_source_priority(&chg_prio);
  inv.set_charger_source_priority_solarfirst_switch(&solarfirst);
  inv.set_charger_source_priority_utility_switch(&utility);
  inv.set_charger_source_priority_solaronly_switch(&solaronly);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);  // charger source priority 2
  const bool solarfirst_before = solarfirst.state;
  const bool utility_before = utility.state;
  const bool solaronly_before = solaronly.state;
  inv.handle_poll_error_(POLLING_P007PIRI);
  EXPECT_TRUE(std::isnan(under_v.state));
  EXPECT_TRUE(std::isnan(bat_type.state));
  EXPECT_TRUE(std::isnan(max_ac_chg.state));
  EXPECT_TRUE(std::isnan(chg_prio.state));
  // A missing field must not be read as priority 0, which flips the switches
  EXPECT_EQ(solarfirst.state, solarfirst_before);
  EXPECT_EQ(utility.state, utility_before);
  EXPECT_EQ(solaronly.state, solaronly_before);
}

TEST(Pi18Lv5048Test, P007piriPollErrorKeepsSelectOption) {
  TestablePipsolar inv;
  PipsolarSelect chg_prio;
  chg_prio.traits.set_options({"Solar first", "Solar and utility", "Only solar"});
  chg_prio.add_status_mapping("0", "Solar first");
  chg_prio.add_status_mapping("1", "Solar and utility");
  chg_prio.add_status_mapping("2", "Only solar");
  inv.set_charger_source_priority_select(&chg_prio);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);  // charger source priority 2
  ASSERT_TRUE(chg_prio.active_index().has_value());
  EXPECT_EQ(*chg_prio.active_index(), 2u);
  // A missing field must not be mapped as code 0 ("Solar first")
  inv.handle_poll_error_(POLLING_P007PIRI);
  ASSERT_TRUE(chg_prio.active_index().has_value());
  EXPECT_EQ(*chg_prio.active_index(), 2u);
}

// ── Short frames (firmware reporting fewer fields) ────────────────────────────
//
// Fields missing at the end of a frame must leave binary sensors unknown
// instead of reporting them as off.

TEST(Pi18Lv5048Test, P007flagShortFrameLeavesMissingFlagsUnknown) {
  TestablePipsolar inv;
  binary_sensor::BinarySensor buzzer, fault_record, power_saving;
  inv.set_silence_buzzer_open_buzzer(&buzzer);
  inv.set_fault_code_record(&fault_record);
  inv.set_power_saving(&power_saving);
  inv.handle_p007flag_("^D0141,1,1,0,0,1,0");  // 7 of 9 flags
  EXPECT_TRUE(buzzer.state);
  EXPECT_FALSE(fault_record.has_state());
  EXPECT_FALSE(power_saving.has_state());
}

TEST(Pi18Lv5048Test, P007flagShortFrameKeepsMissingFlagSwitches) {
  TestablePipsolar inv;
  TestSwitch buzzer, fault_record;
  inv.set_silence_buzzer_open_buzzer_switch(&buzzer);
  inv.set_fault_code_record_switch(&fault_record);
  inv.handle_p007flag_(LV5048_P007FLAG);       // buzzer and fault code record enabled
  inv.handle_p007flag_("^D0160,0,0,0,0,0,0");  // 7 of 9 flags, all disabled
  EXPECT_FALSE(buzzer.state);
  // A missing flag must not switch the fault code record off
  EXPECT_TRUE(fault_record.state);
}

TEST(Pi18Lv5048Test, P006fwsShortFrameLeavesMissingWarningsUnknown) {
  TestablePipsolar inv;
  sensor::Sensor fault_code;
  binary_sensor::BinarySensor line_fail, scc2_low;
  inv.set_fault_code(&fault_code);
  inv.set_warning_line_fail(&line_fail);
  inv.set_warning_scc2_battery_too_low_to_charge(&scc2_low);
  inv.handle_p006fws_("^D02705,1,0,0,0,0,0,0,0,0,0");  // fault code + 10 of 16 warnings
  EXPECT_FLOAT_EQ(fault_code.state, 5.0f);
  EXPECT_TRUE(line_fail.state);
  EXPECT_FALSE(scc2_low.has_state());
}

TEST(Pi18Lv5048Test, P006fwsMissingFaultCodeIsNotZero) {
  TestablePipsolar inv;
  sensor::Sensor fault_code;
  inv.set_fault_code(&fault_code);
  inv.handle_p006fws_("^D003,");
  EXPECT_TRUE(std::isnan(fault_code.state));
}

// ── Poll commands ─────────────────────────────────────────────────────────────

// The 3-digit length counts the payload plus 2 CRC bytes and the CR. SolarPower
// sends ^P006FWS; the LV2424 answers ^P005FWS with no data.
TEST(Pi18Lv5048Test, PollCommandsCarryTheirLength) {
  TestablePipsolar inv;
  sensor::Sensor grid_v, rating_v, mode_id, fault_code, energy, total_power;
  binary_sensor::BinarySensor backlight;
  inv.set_grid_voltage(&grid_v);
  inv.set_grid_rating_voltage(&rating_v);
  inv.set_device_mode_id(&mode_id);
  inv.set_backlight_on(&backlight);
  inv.set_fault_code(&fault_code);
  inv.set_total_generated_energy(&energy);
  inv.set_total_ac_output_active_power(&total_power);

  std::vector<std::string> commands;
  for (size_t i = 0; i < TestablePipsolar::POLLING_COMMANDS_MAX; i++) {
    const std::string command = inv.polling_command(i);
    if (command.empty())
      continue;
    commands.push_back(command);
    ASSERT_GT(command.size(), 5u) << command;
    EXPECT_EQ(command.substr(0, 2), "^P") << command;
    EXPECT_EQ(std::stoi(command.substr(2, 3)), static_cast<int>(command.size() - 5 + 3)) << command;
  }
  EXPECT_EQ(commands.size(), 7u);
  EXPECT_NE(std::find(commands.begin(), commands.end(), "^P006FWS"), commands.end());
}

// ── Answer checks (NAK, length header) ────────────────────────────────────────

TEST(Pi18Lv5048Test, CapturedDataAnswersPassAllChecks) {
  for (const char *frame : {LV5048_RAW_P007FLAG, LV5048_RAW_P006MOD, LV5048_RAW_P005ET}) {
    TestablePipsolar inv;
    inv.receive(frame, strlen(frame));
    EXPECT_TRUE(inv.check_incoming_crc_()) << frame;
    EXPECT_FALSE(inv.is_poll_nak_()) << frame;
    EXPECT_TRUE(inv.check_incoming_header_()) << frame;
  }
}

TEST(Pi18Lv5048Test, CaretZeroAnswerIsNak) {
  TestablePipsolar inv;
  inv.receive(LV5048_RAW_REFUSED);
  ASSERT_TRUE(inv.check_incoming_crc_());
  EXPECT_TRUE(inv.is_poll_nak_());
}

TEST(Pi18Lv5048Test, ParenNakAnswerIsNak) {
  TestablePipsolar inv;
  inv.receive(LV5048_RAW_NAK);
  ASSERT_TRUE(inv.check_incoming_crc_());
  EXPECT_TRUE(inv.is_poll_nak_());
}

TEST(Pi18Lv5048Test, AnswerShorterThanItsHeaderIsRejected) {
  TestablePipsolar inv;
  // LV5048_RAW_P007FLAG with one field lost: the header still says 020
  inv.receive("^D0201,1,0,0,1,0,1,0\xF6=\r");
  EXPECT_FALSE(inv.check_incoming_header_());
}

TEST(Pi18Lv5048Test, AnswerWithoutDataHeaderIsRejected) {
  TestablePipsolar inv;
  inv.receive("^DX201,1,1,0,0,1,0,1,0\xF6=\r");
  EXPECT_FALSE(inv.check_incoming_header_());
  inv.receive(LV5048_RAW_REFUSED);
  EXPECT_FALSE(inv.check_incoming_header_());
}

// ── Robustness ────────────────────────────────────────────────────────────────

TEST(Pi18Lv5048Test, NullSensorsDoNotCrash) {
  TestablePipsolar inv;
  inv.handle_p005gs_(LV5048_P005GS_STANDBY_PV);
  inv.handle_p007piri_(LV5048_P007PIRI_BANANNAJOE);
  inv.handle_p006mod_(LV5048_P006MOD_HYBRID);
  inv.handle_p007flag_(LV5048_P007FLAG);
  inv.handle_p006fws_(LV5048_P006FWS_EEPROM_WARN);
  inv.handle_p006fws_(LV5048_P006FWS_MULTI_FAULT);
  inv.handle_p005et_(LV5048_P005ET_BANANNAJOE);
  inv.handle_p007pgs0_(LV5048_P007PGS0_ACTIVE);
}

TEST(Pi18Lv5048Test, EmptyMessageDoesNotCrash) {
  TestablePipsolar inv;
  sensor::Sensor grid_v;
  inv.set_grid_voltage(&grid_v);
  inv.handle_p005gs_("");
  inv.handle_p007piri_("");
  inv.handle_p006mod_("");
  inv.handle_p007flag_("");
  inv.handle_p006fws_("");
  inv.handle_p005et_("");
  inv.handle_p007pgs0_("");
}

}  // namespace esphome::pi18::testing
