// Alarm sequence: the sound repeats until snooze or off. Snooze: music until the next alarm, then the sound again.
// The next alarm is at alarm time + n x snooze time, where n is the number of times snooze was pressed.
#pragma once
#include <stdint.h>

enum AlarmPhase : uint8_t { ALARM_IDLE, ALARM_SOUND, ALARM_MUSIC };

AlarmPhase alarm_phase();
void alarm_check_time(int hour, int minute);  // call often with the current time
void alarm_loop(bool alarm_on, uint32_t snooze_ms, uint32_t max_ring_ms);
void alarm_stop();                            // the off button; the alarm stays set for the next day
void alarm_snooze();                          // the big button: music until the next alarm; again while snoozing: one snooze later
void alarm_skip();                            // go to the next phase now (for testing)
void alarm_playback_failed();                 // sound or station does not play: use the other one

// Provided by main.cpp
extern uint8_t alarm_hours, alarm_minutes;
void alarm_begins();
void alarm_play_sound();
void alarm_play_music(bool snoozing);
void alarm_silence();
