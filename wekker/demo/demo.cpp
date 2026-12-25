// Display, touch and WiFi test for the 3.5" ST7796 + FT6336U module
#include <Arduino.h>
#include <WiFi.h>
#include <bb_captouch.h>
#include <lvgl.h>
#include "wifi_secrets.h"

#define HOR 320
#define VER 480
static uint32_t draw_buf[HOR * VER / 20 * 2 / 4];
static BBCapTouch touch;
static lv_obj_t *touch_label, *wifi_label, *btn_label, *dot;

static uint32_t tick() { return millis(); }

static void touch_read(lv_indev_t *, lv_indev_data_t *data) {
  TOUCHINFO ti;
  data->state = LV_INDEV_STATE_RELEASED;
  if (touch.getSamples(&ti) && ti.count > 0) {
    data->point.x = constrain(HOR - 1 - ti.x[0], 0, HOR - 1);
    data->point.y = constrain(VER - 1 - ti.y[0], 0, VER - 1);
    data->state = LV_INDEV_STATE_PRESSED;
  }
}

static void on_press(lv_event_t *) {
  lv_point_t p;
  lv_indev_get_point(lv_indev_active(), &p);  // rotated: 480x320
  lv_label_set_text_fmt(touch_label, "Touch: x=%d y=%d", (int)p.x, (int)p.y);
  lv_obj_set_pos(dot, p.x - 8, p.y - 8);
  static uint32_t last = 0;
  if (millis() - last > 200) { last = millis(); Serial.printf("touch x=%d y=%d\r\n", (int)p.x, (int)p.y); }
}

static void on_click(lv_event_t *) {
  static int n = 0;
  lv_label_set_text_fmt(btn_label, "Clicked: %d", ++n);
  Serial.printf("button %d\r\n", n);
}

static lv_obj_t *text(const char *t, lv_align_t a, int x, int y) {
  lv_obj_t *l = lv_label_create(lv_screen_active());
  lv_label_set_text(l, t);
  lv_obj_align(l, a, x, y);
  return l;
}

void setup() {
  Serial.begin(115200);
  Serial.println("\r\ndisplay demo");
  lv_init();
  lv_tick_set_cb(tick);
  lv_display_t *disp = lv_tft_espi_create(HOR, VER, draw_buf, sizeof(draw_buf));
  lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_270);
  Serial.printf("display %dx%d\r\n", (int)lv_display_get_horizontal_resolution(disp), (int)lv_display_get_vertical_resolution(disp));

  int rc = touch.init(32, 15, 2, -1);
  Serial.printf("touch init: %d (0=ok), sensor type: %d (FT6x36=%d)\r\n", rc, touch.sensorType(), CT_TYPE_FT6X36);
  lv_indev_t *indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, touch_read);

  lv_obj_t *scr = lv_screen_active();
  lv_obj_set_style_bg_color(scr, lv_color_black(), 0);
  lv_obj_set_style_text_color(scr, lv_color_white(), 0);
  lv_obj_set_style_text_font(scr, &lv_font_montserrat_20, 0);
  lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_event_cb(scr, on_press, LV_EVENT_PRESSING, NULL);

  text("1", LV_ALIGN_TOP_LEFT, 6, 4);
  text("2", LV_ALIGN_TOP_RIGHT, -6, 4);
  text("3", LV_ALIGN_BOTTOM_LEFT, 6, -4);
  text("4", LV_ALIGN_BOTTOM_RIGHT, -6, -4);
  text("Wekker display demo", LV_ALIGN_TOP_MID, 0, 4);

  const uint32_t colors[] = {0xFF0000, 0x00FF00, 0x0000FF, 0xFFFFFF};
  const char *names[] = {"RED", "GREEN", "BLUE", "WHITE"};
  for (int i = 0; i < 4; i++) {
    lv_obj_t *b = lv_obj_create(scr);
    lv_obj_remove_style_all(b);
    lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(b, 105, 70);
    lv_obj_set_pos(b, 24 + i * 109, 40);
    lv_obj_set_style_bg_color(b, lv_color_hex(colors[i]), 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_t *l = lv_label_create(b);
    lv_label_set_text(l, names[i]);
    lv_obj_set_style_text_color(l, i == 2 ? lv_color_white() : lv_color_black(), 0);
    lv_obj_center(l);
  }

  lv_obj_t *btn = lv_button_create(scr);
  lv_obj_set_size(btn, 180, 60);
  lv_obj_align(btn, LV_ALIGN_CENTER, 0, 10);
  lv_obj_add_event_cb(btn, on_click, LV_EVENT_CLICKED, NULL);
  btn_label = lv_label_create(btn);
  lv_label_set_text(btn_label, "Press me");
  lv_obj_center(btn_label);

  touch_label = text("Touch: -", LV_ALIGN_CENTER, 0, 65);
  wifi_label = text("WiFi: connecting...", LV_ALIGN_CENTER, 0, 100);

  dot = lv_obj_create(scr);
  lv_obj_remove_style_all(dot);
  lv_obj_remove_flag(dot, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_set_size(dot, 16, 16);
  lv_obj_set_pos(dot, -20, -20);
  lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_color(dot, lv_color_hex(0xFFFF00), 0);
  lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);

  lv_timer_handler();  // draw the screen before the scan, which takes a few seconds
  WiFi.mode(WIFI_STA);
  int n = WiFi.scanNetworks(), seen = 0;
  for (int i = 0; i < n; i++)
    if (WiFi.SSID(i) == WIFI_SSID) {
      seen++;
      Serial.printf("network found: channel %d, rssi %d, security %d\r\n", (int)WiFi.channel(i), (int)WiFi.RSSI(i), (int)WiFi.encryptionType(i));
    }
  Serial.printf("scan: %d networks, ours seen %d times\r\n", n, seen);
  WiFi.onEvent([](WiFiEvent_t, WiFiEventInfo_t info) {
    Serial.printf("wifi disconnected, reason %d\r\n", (int)info.wifi_sta_disconnected.reason);
  }, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  static wl_status_t last = WL_IDLE_STATUS;
  wl_status_t st = WiFi.status();
  if (st != last) {
    last = st;
    if (st == WL_CONNECTED) lv_label_set_text_fmt(wifi_label, "WiFi: %s", WiFi.localIP().toString().c_str());
    else lv_label_set_text_fmt(wifi_label, "WiFi: not connected (%d)", (int)st);
    Serial.printf("wifi status %d, rssi %d\r\n", (int)st, (int)WiFi.RSSI());
  }
  lv_timer_handler();
  delay(5);
}
