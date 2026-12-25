#pragma once
#include <stdint.h>
#define SETTINGS_VERSION 2
constexpr uint8_t DefaultAlarmMinutes = 5;
constexpr uint8_t MaxAlarmMinutes = 60;
struct Settings {
  uint8_t version, alarm_on, alarm_hours, alarm_minutes, alarm_volume, snooze_minutes, station, volume, radio_on;
  uint16_t alarm_duration_minutes;  // same offset as the reserved field in version 1
  char alarm_file[64];
};
