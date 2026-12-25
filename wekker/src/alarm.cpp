#include "alarm.h"
#include <Arduino.h>
#include <time.h>

#define RETRY_MS 2000  // pause before trying the other source

static AlarmPhase phase = ALARM_IDLE;
static bool triggered, failed, skip;
static uint32_t failed_at, snooze_s = 300;
static bool ring_timer_active;
static uint32_t ring_started_ms;
static time_t alarm_started, next_alarm;  // seconds; alarm_started is the alarm time itself
static time_t last_snooze;                 // when snooze was last pressed
static uint32_t snoozes;

static void print_next_alarm() {
  struct tm t;
  localtime_r(&next_alarm, &t);
  Serial.printf("snoozed %u times, next alarm at %02d:%02d:%02d\r\n", (unsigned)snoozes, t.tm_hour, t.tm_min, t.tm_sec);
}

// alarm time + n x snooze time; when that is not later than "after" (snooze pressed late), the first one that is
static void plan_next_alarm(time_t after) {
  time_t n = snoozes;
  if (after >= alarm_started) n = max(n, (time_t)((after - alarm_started) / snooze_s + 1));
  next_alarm = alarm_started + n * snooze_s;
  print_next_alarm();
}

// The snooze time was changed while snoozing. Count it from the last press of snooze, or from now when
// that much time has already passed. Rounded to whole minutes; later snoozes continue from the new time.
static void replan_next_alarm(time_t now) {
  bool passed = (time_t)snooze_s < now - last_snooze;
  next_alarm = ((passed ? now : last_snooze) + 30) / 60 * 60 + snooze_s;
  if (next_alarm <= now) next_alarm += 60;  // rounding down must not start the alarm at once
  print_next_alarm();
  alarm_started = next_alarm;
  snoozes = 0;
}

static void enter(AlarmPhase p, bool snoozing = false) {
  phase = p;
  failed = skip = false;
  Serial.printf("alarm phase %d\r\n", p);
  if (p == ALARM_SOUND) {
    if (!ring_timer_active) {
      ring_started_ms = millis();
      ring_timer_active = true;
    }
    alarm_play_sound();
  }
  if (p == ALARM_MUSIC) {
    last_snooze = time(NULL);
    plan_next_alarm(last_snooze);
    alarm_play_music(snoozing);
  }
  if (p == ALARM_IDLE) {
    ring_timer_active = false;
    alarm_silence();
  }
}

AlarmPhase alarm_phase() { return phase; }

// Compare only when the minute changes: switching the alarm off does not start it again in the same
// minute, and stepping past the current time while setting the alarm does not start it either.
void alarm_check_time(int hour, int minute) {
  static int last = -1;
  int now = hour * 60 + minute;
  if (now == last) return;
  last = now;
  if (now == alarm_hours * 60 + alarm_minutes) triggered = true;
}

void alarm_loop(bool alarm_on, uint32_t snooze_ms, uint32_t max_ring_ms) {
  bool start = triggered && alarm_on;
  triggered = false;
  time_t now = time(NULL);
  if (snooze_s != snooze_ms / 1000) {
    snooze_s = snooze_ms / 1000;
    if (phase == ALARM_MUSIC) replan_next_alarm(now);
  }
  if (ring_timer_active && millis() - ring_started_ms >= max_ring_ms) {
    enter(ALARM_IDLE);
    return;
  }
  bool next = skip || (failed && millis() - failed_at > RETRY_MS);
  switch (phase) {
    case ALARM_IDLE:
      skip = false;
      if (start) {
        alarm_started = now - now % 60;
        snoozes = 0;
        alarm_begins();
        enter(ALARM_SOUND);
      }
      break;
    case ALARM_SOUND:
      if (!alarm_on) enter(ALARM_IDLE);
      else if (next) enter(ALARM_MUSIC);
      break;
    case ALARM_MUSIC:
      if (!alarm_on) enter(ALARM_IDLE);
      else if (next || now >= next_alarm) enter(ALARM_SOUND);
      break;
  }
}

void alarm_stop() { if (phase != ALARM_IDLE) enter(ALARM_IDLE); }
void alarm_snooze() {
  if (phase == ALARM_IDLE) return;
  ring_timer_active = false;
  snoozes++;
  if (phase == ALARM_SOUND) enter(ALARM_MUSIC, true);
  else {
    last_snooze = time(NULL);
    plan_next_alarm(next_alarm);  // pressed again: one snooze later
  }
}
void alarm_skip() { skip = true; }
void alarm_playback_failed() {
  if (!failed) failed_at = millis();
  failed = true;
}
