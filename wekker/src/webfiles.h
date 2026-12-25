// Web page to manage the alarm sounds on LittleFS. Runs in its own task.
#pragma once
#include <stdint.h>

enum WebCommandType : uint8_t { WEB_PLAY, WEB_STOP, WEB_SET_ALARM_FILE };
struct WebCommand { WebCommandType type; char file[64]; };

void webfiles_begin(const char *hostname);
bool webfiles_get_command(WebCommand *command);  // call from the UI loop

// Provided by main.cpp
extern char alarm_file[64];
