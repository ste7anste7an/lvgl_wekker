// Audio player running in its own task, so connecting never blocks the user interface.
#pragma once
#include <stdint.h>

enum RadioState : uint8_t {
  RADIO_CONNECTING,
  RADIO_PLAYING,
  RADIO_UNAVAILABLE,  // could not connect, or no audio received
  RADIO_ENDED,        // was playing, but the file or stream stopped
  RADIO_REPEATED      // a looping file starts again
};

struct RadioEvent {
  bool is_title;      // true: title is valid, false: state is valid
  RadioState state;
  char title[100];
};

void radio_begin(int bclk, int lrc, int dout);
// Play a stream (http...) or a file on LittleFS (/...). Returns at once; the latest request wins.
void radio_play(const char *source, uint8_t volume, bool loop = false, bool fade_in = false);
void radio_stop();
bool radio_file_open();                            // true while a LittleFS file is being played
void radio_set_volume(uint8_t volume);
bool radio_get_event(RadioEvent *event);           // call from the UI loop; false: nothing new
