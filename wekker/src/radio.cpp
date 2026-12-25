#include "radio.h"
#include <Arduino.h>
#include <LittleFS.h>
#include "Audio.h"

#define MIN_LOOP_MS 100         // a file that stops sooner than this is broken
#define START_TIMEOUT_MS 12000  // give up when no audio arrives within this time

constexpr uint8_t FadeStartVolume = 3;
constexpr uint32_t FadeDurationMs = 10000;

struct PlayRequest { uint32_t id; bool loop; bool fade_in; char source[256]; };  // empty source: stop
struct QueuedEvent { uint32_t id; RadioEvent event; };

static Audio audio;
static QueueHandle_t requests;            // length 1: a newer request replaces the older one
static QueueHandle_t events;
static volatile uint8_t wanted_volume;
static volatile uint32_t last_request_id; // written by the UI
static uint32_t current_id;               // used by the audio task only
static bool got_audio;
static volatile bool file_open;

static void post(const RadioEvent &e) {
  QueuedEvent q = {current_id, e};
  xQueueSend(events, &q, 0);
}

static void post_state(RadioState s) {
  RadioEvent e = {};
  e.state = s;
  Serial.printf("radio state %d\r\n", s);
  post(e);
}

static void radio_task(void *) {
  PlayRequest req = {};
  RadioState state = RADIO_ENDED;
  uint32_t started = 0;
  uint32_t fade_started = 0;
  uint8_t volume = 255;
  for (;;) {
    if (xQueueReceive(requests, &req, 0) == pdTRUE) {
      current_id = req.id;
      got_audio = false;
      audio.stopSong();
      file_open = false;
      if (!req.source[0]) {
        state = RADIO_ENDED;  // stopped on request: no event
      } else {
        state = RADIO_CONNECTING;
        post_state(state);
        started = millis();
        bool ok;
        if (req.source[0] == '/') {
          ok = LittleFS.exists(req.source) && audio.connecttoFS(LittleFS, req.source);
          file_open = ok;
        } else {
          ok = audio.connecttohost(req.source);
        }
        if (!ok) {
          state = RADIO_UNAVAILABLE;
          post_state(state);
        }
      }
    }
    const uint8_t target = wanted_volume;
    uint8_t next_volume = target;
    if (req.fade_in && target > FadeStartVolume) {
      const uint32_t elapsed = state == RADIO_PLAYING ? millis() - fade_started : 0;
      if (elapsed < FadeDurationMs) {
        next_volume = FadeStartVolume + (target - FadeStartVolume) * elapsed / FadeDurationMs;
      } else {
        req.fade_in = false;
      }
    }
    if (volume != next_volume) {
      volume = next_volume;
      audio.setVolume(volume);
    }
    audio.loop();
    if (state == RADIO_CONNECTING) {
      if (got_audio) {
        fade_started = millis();
        state = RADIO_PLAYING;
        post_state(state);
      } else if (!audio.isRunning() || millis() - started > START_TIMEOUT_MS) {
        audio.stopSong();
        state = RADIO_UNAVAILABLE;
        post_state(state);
      }
    } else if (state == RADIO_PLAYING && !audio.isRunning() && file_open && req.loop &&
               millis() - started > MIN_LOOP_MS && audio.connecttoFS(LittleFS, req.source)) {
      // Repeat the file ourselves: setFileLoop() of the library gives decode errors at every repeat
      started = millis();
      post_state(RADIO_REPEATED);
    } else if (state == RADIO_PLAYING && !audio.isRunning()) {
      state = RADIO_ENDED;
      post_state(state);
    }
    if (file_open && !audio.isRunning()) file_open = false;
    vTaskDelay(1);
  }
}

void radio_begin(int bclk, int lrc, int dout) {
  audio.setPinout(bclk, lrc, dout);
  // The library expects milliseconds, but Arduino core 2.x takes these values as seconds
  audio.setConnectionTimeout(3, 5);
  requests = xQueueCreate(1, sizeof(PlayRequest));
  events = xQueueCreate(8, sizeof(QueuedEvent));
  xTaskCreatePinnedToCore(radio_task, "radio", 12 * 1024, NULL, 2, NULL, 0);  // the UI runs on core 1
}

void radio_set_volume(uint8_t volume) { wanted_volume = volume; }

static void request(const char *source, bool loop, bool fade_in) {
  PlayRequest req;
  req.id = last_request_id + 1;
  last_request_id = req.id;
  req.loop = loop;
  req.fade_in = fade_in;
  strlcpy(req.source, source, sizeof(req.source));
  xQueueOverwrite(requests, &req);
}

void radio_play(const char *source, uint8_t volume, bool loop, bool fade_in) {
  wanted_volume = volume;
  request(source, loop, fade_in);
}

void radio_stop() { request("", false, false); }
bool radio_file_open() { return file_open; }

bool radio_get_event(RadioEvent *event) {
  QueuedEvent q;
  while (xQueueReceive(events, &q, 0) == pdTRUE) {
    if (q.id != last_request_id) continue;  // belongs to a station that is no longer selected
    *event = q.event;
    return true;
  }
  return false;
}

// Callbacks from the audio library; they run in the audio task
void audio_info(const char *info) {
  Serial.print("info        "); Serial.println(info);
  // AAC playlists (BBC) never report through audio_bitrate()
  if (strncmp(info, "stream ready", 12) == 0) got_audio = true;
}
void audio_showstation(const char *info) { Serial.print("station     "); Serial.println(info); }
void audio_bitrate(const char *info) {
  Serial.print("bitrate     "); Serial.println(info);
  got_audio = true;
}
void audio_showstreamtitle(const char *info) {
  RadioEvent e = {};
  e.is_title = true;
  strlcpy(e.title, info, sizeof(e.title));
  post(e);
}
