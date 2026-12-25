#include <Arduino.h>

/*Using LVGL with Arduino requires some extra steps:
 *Be sure to read the docs here: https://docs.lvgl.io/master/integration/framework/arduino.html  */

#include <lvgl.h>
#if LV_USE_TFT_ESPI
#include <TFT_eSPI.h>
#include "ui.h"
#include "vars.h"
#include "settings.h"
#endif
#define TOUCH

#include <time.h>
#include <esp_sntp.h>
const char* ntpServer = "pool.ntp.org";  // NTP server
const char* timeZone = "CET-1CEST,M3.5.0,M10.5.0/3";  // Central Europe, with automatic summer time
struct tm timeinfo;

uint8_t alarm_hours=7;
uint8_t alarm_minutes=0;
uint8_t snooze_minutes=5;
static uint8_t alarm_duration_minutes = DefaultAlarmMinutes;
uint8_t radio_volume=5;
uint8_t alarm_volume=15;

char alarm_file[64]="/alarm.mp3";
bool radio_on=true;
bool alarm_off_pressed=false;
bool radio_button_pressed=false;
bool alarm_radio=true;                   // play the radio while snoozing; on again at every new alarm
bool alarm_snooze_pressed=false;         // set by the Snooze button; a physical button can set it too
static lv_timer_t * flash_time_timer = NULL; // declare a timer that used to get time info 

extern "C" {  // actions.c
void update_alarm_volume();
void update_radio_volume();
void update_alarm();
void update_snooze();
}

#include <Preferences.h>
#include <bb_captouch.h>
#include <SPI.h>
#include <WiFi.h>
#include "wifi_secrets.h"
#include <LittleFS.h>
#include <mbedtls/platform.h>
#include "radio.h"
#include "alarm.h"
#include "webfiles.h"

// I2S pins
#define I2S_DOUT      19
#define I2S_BCLK      20
#define I2S_LRC       21
#define IR_RECV       22


Preferences pref;

String ssid =     WIFI_SSID;      // see include/wifi_secrets.h
String password = WIFI_PASSWORD;

String stations[] ={
        "https://icecast.omroep.nl/radio4-bb-mp3",
        "https://icecast.vrtcdn.be/klara-high.mp3",
         "https://as-hls-ww-live.akamaized.net/pool_23461179/live/ww/bbc_radio_three/bbc_radio_three.isml/bbc_radio_three-audio%3d96000.norewind.m3u8",
         "https://wwfm.streamguys1.com/live-mp3",
};

// "https://stream.radiofrance.fr/francemusiquebaroque/francemusiquebaroque_hifi.m3u8",
//  "https://stream.radiofrance.fr/francemusiqueconcertsradiofrance/francemusiqueconcertsradiofrance_hifi.m3u8",

String station_names[] ={
        "NPO Radio 4",
        "VRT Klara",
        "BBC 3 Classic",
        "Classical music stream",
        
};

uint8_t max_volume   = 21;
uint8_t max_stations = 3;   //will be set later
uint8_t cur_station  = 0;   //current station(nr), will be set later
uint8_t cur_volume   = 2;   //will be set from stored preferences
uint8_t old_volume   = 2;
uint8_t radio_station=0;
uint8_t old_radio_station=0;

char info_id3[100];


/*To use the built-in examples and demos of LVGL uncomment the includes below respectively.
 *You also need to copy `lvgl/examples` to `lvgl/src/examples`. Similarly for the demos `lvgl/demos` to `lvgl/src/demos`.
 *Note that the `lv_examples` library is for LVGL v7 and you shouldn't install it for this version (since LVGL v8)
 *as the examples and demos are now part of the main LVGL library. */

//#include <examples/lv_examples.h>
//#include <demos/lv_demos.h>
// FT6336U capacitive touch (I2C), CTP_INT is not connected
#define TOUCH_SDA 32
#define TOUCH_SCL 15
#define TOUCH_RST 2
#define TOUCH_INT -1
BBCapTouch touch;

/*Set to your screen resolution and rotation*/
#define TFT_HOR_RES   320
#define TFT_VER_RES   480
#define TFT_ROTATION  LV_DISPLAY_ROTATION_270

/*LVGL draw into this buffer, 1/10 screen size usually works well. The size is in bytes*/
#define DRAW_BUF_SIZE (TFT_HOR_RES * TFT_VER_RES / 10 * (LV_COLOR_DEPTH / 8))
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

#if LV_USE_LOG != 0
void my_print( lv_log_level_t level, const char * buf )
{
    LV_UNUSED(level);
    Serial.println(buf);
    Serial.flush();
}
#endif

/* LVGL calls it when a rendered image needs to copied to the display*/
void my_disp_flush( lv_display_t *disp, const lv_area_t *area, uint8_t * px_map)
{
    /*Copy `px map` to the `area`*/
    
    /*For example ("my_..." functions needs to be implemented by you)
    uint32_t w = lv_area_get_width(area);
    uint32_t h = lv_area_get_height(area);

    my_set_window(area->x1, area->y1, w, h);
    my_draw_bitmaps(px_map, w * h);
     */

    /*Call it to tell LVGL you are ready*/
    lv_display_flush_ready(disp);
}

/*Read the touchpad*/
void my_touchpad_read(lv_indev_t *indev_driver, lv_indev_data_t *data) {

#ifdef TOUCH
    TOUCHINFO ti;
    data->state = LV_INDEV_STATE_RELEASED;
    if (touch.getSamples(&ti) && ti.count > 0) {
        /* The touch panel is mounted upside down relative to the display */
        data->point.x = constrain(TFT_HOR_RES - 1 - ti.x[0], 0, TFT_HOR_RES - 1);
        data->point.y = constrain(TFT_VER_RES - 1 - ti.y[0], 0, TFT_VER_RES - 1);
        data->state = LV_INDEV_STATE_PRESSED;
    }
#endif
}

void flash_time_timer_callback(lv_timer_t * timer)
{
  char current_time[16];
  if (!getLocalTime(&timeinfo, 0)) return;  // no time from the internet yet
  snprintf(current_time, sizeof(current_time), "%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min);
  set_var_text_time(current_time);
  snprintf(current_time, sizeof(current_time), "%02d", timeinfo.tm_sec);
  set_var_text_seconds(current_time);
  alarm_check_time(timeinfo.tm_hour, timeinfo.tm_min);
}


void connect_to_wifi()
{
   loadScreen(SCREEN_ID_BOOT);
   // Several access points share this name: scan all channels and use the strongest
   WiFi.mode(WIFI_STA);
   WiFi.setSleep(false);  // steadier radio and a faster web page
   WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
   WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
   WiFi.begin(ssid.c_str(), password.c_str());
   int progress=0;
   while (WiFi.status() != WL_CONNECTED){
        lv_timer_handler(); /* let the GUI do its work */
        ui_tick();
        delay(20);
        progress++;
        Serial.printf("progress %d\r\n",progress/100);
        set_var_boot_progress(progress);
    }
   // log_i("Connect to %s", WiFi.SSID().c_str());
   // log_i("Connect to %s", WiFi.localIP().c_str());
   Serial.println(WiFi.localIP());
   Serial.printf("wifi rssi %d\r\n", (int)WiFi.RSSI());
    set_var_boot_ip_text(WiFi.localIP().toString().c_str());
    for (int i=0; i<300; i++) {}
      delay(30);
        lv_timer_handler(); /* let the GUI do its work */
        ui_tick();
      
    loadScreen(SCREEN_ID_MAIN);
}


/*use Arduinos millis() as tick source*/
static uint32_t my_tick(void)
{
    return millis();
}

void replace_newlines(char *str, char replacement) {
    if (str == NULL) {
        return;
    }
    
    while (*str != '\0') {
        if (*str == '\n') {
            *str = replacement;
        }
        if (*str<32 or *str>127) {
          *str = '_';
        }
        str++;
    }
}


// Show the selected station at once, but only connect when the user stops browsing
#define STATION_SETTLE_MS 500
bool station_pending=false;
uint32_t station_changed_at=0;
bool previewing=false;      // a sound started from the web page is playing

void show_station(const char *title) {
  set_var_text_radio_station(station_names[cur_station].c_str());
  set_var_text_radio_title(title);
}

void play_station(bool fade_in = false) {
  station_pending=false;
  previewing=false;
  radio_on=true;
  alarm_radio=true;
  show_station("");
  radio_play(stations[cur_station].c_str(), cur_volume, false, fade_in);
}

void stop_station() {
  station_pending=false;
  previewing=false;
  radio_on=false;
  radio_stop();
  show_station("Radio off");
}

// The alarm sound starts softly and gets louder at every repeat, up to the alarm volume
#define ALARM_START_LEVEL 3
#define ALARM_LEVEL_STEP 1
uint8_t alarm_level=0;

void set_alarm_level(int level) {
  alarm_level=min(level, (int)alarm_volume);
  radio_set_volume(alarm_level);
  Serial.printf("alarm level %d of %d\r\n", alarm_level, alarm_volume);
}

void show_alarm_level() {
  char text[16];
  if (alarm_phase()==ALARM_SOUND) snprintf(text, sizeof(text), "vol %d/%d", alarm_level, alarm_volume);
  else snprintf(text, sizeof(text), "vol %d", alarm_volume);
  set_var_text_alarm_level(text);
}

// ---- used by alarm.cpp
void alarm_play_sound() {
  station_pending=false;
  previewing=false;
  set_var_text_radio_station("Alarm");
  set_var_text_radio_title("");
  set_alarm_level(ALARM_START_LEVEL);
  radio_play(alarm_file, alarm_level, true);
}
void alarm_begins() { alarm_radio=true; }
void alarm_play_music(bool snoozing) { if (alarm_radio) play_station(snoozing); else stop_station(); }
void alarm_silence() { stop_station(); }

void loop_radio_events() {
  RadioEvent e;
  while (radio_get_event(&e)) {
    bool failed = !e.is_title && (e.state==RADIO_UNAVAILABLE || e.state==RADIO_ENDED);
    if (alarm_phase()!=ALARM_IDLE && failed && !station_pending && !previewing) alarm_playback_failed();
    if (previewing) {
      if (failed) { if (radio_on) play_station(); else stop_station(); }
      continue;
    }
    if (alarm_phase()==ALARM_SOUND && !e.is_title && e.state==RADIO_REPEATED && alarm_level<alarm_volume)
      set_alarm_level(alarm_level+ALARM_LEVEL_STEP);
    if (station_pending || alarm_phase()==ALARM_SOUND) continue;
    if (e.is_title) {
      replace_newlines(e.title, ' ');
      set_var_text_radio_title(e.title);
    } else if (e.state==RADIO_CONNECTING) {
      set_var_text_radio_title("Connecting...");
    } else if (e.state==RADIO_PLAYING) {
      if (strcmp(get_var_text_radio_title(),"Connecting...")==0) set_var_text_radio_title("");
    } else {
      set_var_text_radio_title("Station not available");
    }
  }
}

void loop_web_commands() {
  WebCommand c;
  while (webfiles_get_command(&c)) {
    if (c.type==WEB_SET_ALARM_FILE) strlcpy(alarm_file, c.file, sizeof(alarm_file));
    if (alarm_phase()==ALARM_SOUND) continue;
    if (c.type==WEB_PLAY) {
      Serial.printf("web: play %s\r\n", c.file);
      station_pending=false;
      previewing=true;
      radio_play(c.file, alarm_volume);
    }
    if (c.type==WEB_STOP && previewing) { if (radio_on) play_station(); else stop_station(); }
  }
}

void loop_ui_check(){
  static bool shown_alarm=!get_var_alarm_set();
  static uint8_t old_alarm_volume=alarm_volume;
  loop_radio_events();
  loop_web_commands();
  bool sounding = alarm_phase()==ALARM_SOUND;

  if (shown_alarm!=get_var_alarm_set()) {
    shown_alarm=get_var_alarm_set();
    set_var_alarm_symbol(shown_alarm ? LV_SYMBOL_BELL : "");
  }
  if (cur_volume!=old_volume) {
    old_volume=cur_volume;
    if (!sounding && !previewing) radio_set_volume(cur_volume);
  }
  if (alarm_volume!=old_alarm_volume) {
    old_alarm_volume=alarm_volume;
    if (sounding) set_alarm_level(alarm_level);
    else if (previewing) radio_set_volume(alarm_volume);
  }
  if (cur_station!=radio_station) {
    cur_station=radio_station;
    if (!sounding) {   // during the alarm sound the new station is used when the music starts
      show_station("");
      station_pending=true;
      station_changed_at=millis();
    }
  }
  if (station_pending && millis()-station_changed_at>STATION_SETTLE_MS) play_station();

  if (alarm_snooze_pressed) {
    alarm_snooze_pressed=false;
    Serial.println("snooze button");
    alarm_snooze();
  }
  if (alarm_off_pressed) {   // ends today's alarm; it stays set for the next day
    alarm_off_pressed=false;
    Serial.println("off button");
    if (alarm_phase()!=ALARM_IDLE) alarm_stop();
    else if (radio_on) stop_station();
  }
  if (radio_button_pressed) {
    radio_button_pressed=false;
    Serial.println("radio button");
    if (sounding) {   // the alarm keeps sounding; this chooses what snooze will do
      alarm_radio=!alarm_radio;
      set_var_text_radio_title(alarm_radio ? "Snooze with radio" : "Snooze without radio");
    } else if (radio_on) {
      stop_station();
      if (alarm_phase()==ALARM_MUSIC) alarm_radio=false;
    } else play_station();
  }
  alarm_loop(get_var_alarm_set(), snooze_minutes * 60000UL, alarm_duration_minutes * 60000UL);
  show_alarm_level();
  set_var_radio_enabled(alarm_phase()==ALARM_SOUND ? alarm_radio : radio_on);
  set_var_snooze_symbol(alarm_phase()==ALARM_MUSIC && millis()%1000<500 ? "Zz" : "");  // flashes while snoozing
}

// ---- settings survive a power cut
Settings current_settings() {
  Settings c;
  memset(&c, 0, sizeof(c));
  c.version=SETTINGS_VERSION;
  c.alarm_on=get_var_alarm_set(); c.alarm_hours=alarm_hours; c.alarm_minutes=alarm_minutes;
  c.alarm_volume=alarm_volume; c.snooze_minutes=snooze_minutes;
  c.alarm_duration_minutes = alarm_duration_minutes;
  c.station=cur_station; c.volume=cur_volume; c.radio_on=radio_on;
  strlcpy(c.alarm_file, alarm_file, sizeof(c.alarm_file));
  return c;
}

void load_settings() {
  Settings c;
  pref.begin("WebRadio", false);
  if (pref.getBytes("settings", &c, sizeof(c))==sizeof(c) &&
      (c.version == 1 || c.version == SETTINGS_VERSION)) {
    set_var_alarm_set(c.alarm_on);
    alarm_hours=c.alarm_hours%24; alarm_minutes=c.alarm_minutes%60;
    alarm_volume=min(c.alarm_volume, max_volume); snooze_minutes=constrain(c.snooze_minutes, 1, 60);
    if (c.version == SETTINGS_VERSION && c.alarm_duration_minutes >= 1 &&
        c.alarm_duration_minutes <= MaxAlarmMinutes) {
      alarm_duration_minutes = c.alarm_duration_minutes;
    }
    cur_station=c.station; cur_volume=min(c.volume, max_volume); radio_on=c.radio_on;
    c.alarm_file[sizeof(c.alarm_file)-1]=0;
    strlcpy(alarm_file, c.alarm_file, sizeof(alarm_file));
  } else {
    cur_station=pref.getShort("station", 0);
    cur_volume=min((int)pref.getShort("volume", 10), (int)max_volume);
  }
  if (cur_station>=max_stations) cur_station=0;
  radio_station=cur_station;
  old_volume=cur_volume;
  update_alarm(); update_snooze(); update_alarm_volume(); update_radio_volume();
  Serial.printf("settings: alarm %02d:%02d %s, volume %d, snooze %d min, station %d, radio %s volume %d\r\n",
                alarm_hours, alarm_minutes, get_var_alarm_set() ? "on" : "off", alarm_volume, snooze_minutes,
                cur_station, radio_on ? "on" : "off", cur_volume);
}

// Write only when nothing changed for 3 seconds, to spare the flash
void loop_save_settings() {
  static Settings saved=current_settings(), last=saved;
  static uint32_t changed_at=0;
  Settings now=current_settings();
  if (memcmp(&now, &last, sizeof(now))) { last=now; changed_at=millis(); }
  if (memcmp(&now, &saved, sizeof(now)) && millis()-changed_at>3000) {
    pref.putBytes("settings", &now, sizeof(now));
    saved=now;
    Serial.println("settings saved");
  }
}


// Build the duration control alongside the generated Alarm screen.
static void change_alarm_duration(lv_event_t *event, int step) {
  alarm_duration_minutes = constrain(alarm_duration_minutes + step, 1, MaxAlarmMinutes);
  auto *value = static_cast<lv_obj_t *>(lv_event_get_user_data(event));
  lv_label_set_text_fmt(value, "%u", static_cast<unsigned>(alarm_duration_minutes));
}

static void create_alarm_duration_control() {
  lv_obj_t *screen = objects.alarm;
  lv_obj_t *caption = lv_label_create(screen);
  lv_label_set_text_static(caption, "Max ring (min)");
  lv_obj_set_width(caption, 128);
  lv_obj_set_style_text_align(caption, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_set_pos(caption, 204, 10);

  lv_obj_t *value = lv_label_create(screen);
  lv_label_set_text_fmt(value, "%u", static_cast<unsigned>(alarm_duration_minutes));
  lv_obj_set_style_text_font(value, &lv_font_montserrat_24, LV_PART_MAIN);
  lv_obj_set_style_text_align(value, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_set_width(value, 44);
  lv_obj_set_pos(value, 248, 42);

  lv_obj_t *minus = lv_button_create(screen);
  lv_obj_set_pos(minus, 214, 35);
  lv_obj_set_size(minus, 34, 44);
  lv_obj_t *minus_label = lv_label_create(minus);
  lv_label_set_text_static(minus_label, "-");
  lv_obj_center(minus_label);
  lv_obj_add_event_cb(minus, [](lv_event_t *event) { change_alarm_duration(event, -1); }, LV_EVENT_CLICKED, value);

  lv_obj_t *plus = lv_button_create(screen);
  lv_obj_set_pos(plus, 292, 35);
  lv_obj_set_size(plus, 36, 44);
  lv_obj_t *plus_label = lv_label_create(plus);
  lv_label_set_text_static(plus_label, "+");
  lv_obj_center(plus_label);
  lv_obj_add_event_cb(plus, [](lv_event_t *event) { change_alarm_duration(event, 1); }, LV_EVENT_CLICKED, value);
}

void setup()
{
    String LVGL_Arduino = "Hello Arduino! ";
    LVGL_Arduino += String('V') + lv_version_major() + "." + lv_version_minor() + "." + lv_version_patch();

    Serial.begin( 115200 );
    Serial.println( LVGL_Arduino );


    max_stations= sizeof(stations)/sizeof(stations[0]); log_i("max stations %i", max_stations);

    // Encrypted connections need about 45 KB: use PSRAM, the internal RAM is too small for everything
    mbedtls_platform_set_calloc_free([](size_t n, size_t size) { return ps_calloc(n, size); }, free);

    load_settings();
    if (!LittleFS.begin(true)) Serial.println("LittleFS mount failed");

    lv_init();

    /*Set a tick source so that LVGL will know how much time elapsed. */
    lv_tick_set_cb(my_tick);

    /* register print function for debugging */
#if LV_USE_LOG != 0
    lv_log_register_print_cb( my_print );
#endif

    lv_display_t * disp;
#if LV_USE_TFT_ESPI
    /*TFT_eSPI can be enabled lv_conf.h to initialize the display in a simple way*/
    disp = lv_tft_espi_create(TFT_HOR_RES, TFT_VER_RES, draw_buf, sizeof(draw_buf));
    //lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    
    lv_display_set_rotation(disp, TFT_ROTATION);

#else
    /*Else create a display yourself*/
    disp = lv_display_create(TFT_HOR_RES, TFT_VER_RES);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, draw_buf, NULL, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
#endif

    /*Initialize the touch controller and its LVGL input device*/
    int touch_rc = touch.init(TOUCH_SDA, TOUCH_SCL, TOUCH_RST, TOUCH_INT);
    Serial.printf("touch init: %d, sensor type: %d\r\n", touch_rc, touch.sensorType());
    lv_indev_t * indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER); /*Touchpad should have POINTER type*/
    lv_indev_set_read_cb(indev, my_touchpad_read);

    ui_init();
    create_alarm_duration_control();
    Serial.println("ui_init done");
    connect_to_wifi();
    Serial.println("wifi setup done");
          lv_timer_handler(); /* let the GUI do its work */
        ui_tick();
  
    loadScreen(SCREEN_ID_MAIN);
          lv_timer_handler(); /* let the GUI do its work */
        ui_tick();
  
    sntp_set_time_sync_notification_cb([](struct timeval *) { Serial.printf("time synchronised after %lu ms\r\n", millis()); });
    configTzTime(timeZone, ntpServer, "time.google.com", "time.cloudflare.com"); // keeps itself in sync from here on

    radio_begin(I2S_BCLK, I2S_LRC, I2S_DOUT);
    if (radio_on) play_station(); else stop_station();
    webfiles_begin("wekker");

    Serial.println("audio done");
    
    flash_time_timer    = lv_timer_create(flash_time_timer_callback, 100, NULL);
    // lv_obj_t *label = lv_label_create( lv_screen_active() );
    // lv_label_set_text( label, "Hello Arduino, I'm LVGL!" );
    // lv_obj_align( label, LV_ALIGN_CENTER, 0, 0 );
    //loadScreen(SCREEN_ID_ALARM);
    Serial.println( "Setup done" );
}

// Serial test commands
void loop_serial() {
  static uint8_t h, m; static bool on;
  int c = Serial.read();
  if (c>='1' && c<='9') { snooze_minutes=c-'0'; update_snooze(); }        // snooze time in minutes
  switch (c) {
    case 'n': if (radio_station<max_stations-1) radio_station++; break;   // next station
    case 'p': if (radio_station>0) radio_station--; break;                // previous station
    case 'o': alarm_off_pressed=true; break;                              // off button
    case 'r': radio_button_pressed=true; break;                           // radio button
    case 's': alarm_snooze_pressed=true; break;                           // snooze button
    case 'k': alarm_skip(); break;                                        // go to the next alarm phase
    case 't':                                                             // alarm at the next minute
      if (!getLocalTime(&timeinfo, 0)) { Serial.println("no time yet"); break; }
      h=alarm_hours; m=alarm_minutes; on=get_var_alarm_set();
      alarm_minutes=(timeinfo.tm_min+1)%60; alarm_hours=(timeinfo.tm_hour+(alarm_minutes==0))%24;
      set_var_alarm_set(true); update_alarm();
      Serial.printf("alarm test at %02d:%02d\r\n", alarm_hours, alarm_minutes);
      break;
    case 'u': alarm_hours=h; alarm_minutes=m; set_var_alarm_set(on); update_alarm(); break;  // undo t
    case 'g':                                                             // time all screen changes
      for (int id : {SCREEN_ID_ALARM, SCREEN_ID_SNOOZE, SCREEN_ID_SETTINGS, SCREEN_ID_RADIO, SCREEN_ID_MAIN}) {
        uint32_t t=millis();
        loadScreen((ScreensEnum)id); ui_tick();
        lv_refr_now(NULL);
        Serial.printf("screen %d drawn in %u ms\r\n", id, (unsigned)(millis()-t));
      }
      break;
  }
}

void loop()
{
    static uint32_t last = millis();
    uint32_t now = millis();
    if (now-last>200) Serial.printf("ui blocked %u ms\r\n", (unsigned)(now-last));
    last = now;

    lv_timer_handler(); /* let the GUI do its work */
    ui_tick();
    loop_ui_check();
    loop_save_settings();
    loop_serial();
    delay(1);
}
