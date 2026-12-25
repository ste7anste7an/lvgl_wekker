#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

static void event_handler_cb_alarm_alarm_on_off(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_alarm_set(value);
        }
    }
}

static void event_handler_cb_main_main_radio_button(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_radio_enabled(value);
        }
    }
}

//
// Screens
//

void create_screen_alarm() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.alarm = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    {
        lv_obj_t *parent_obj = obj;
        {
            // alarm_alarm_time
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.alarm_alarm_time = obj;
            lv_obj_set_pos(obj, 95, 179);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_60, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xe12727), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // alarm_btn_hr_plus
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.alarm_btn_hr_plus = obj;
            lv_obj_set_pos(obj, 24, 106);
            lv_obj_set_size(obj, 130, 66);
            lv_obj_add_event_cb(obj, action_alarm_hour_plus_action, LV_EVENT_PRESSED, (void *)0);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "HRS +");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 24, 244);
            lv_obj_set_size(obj, 130, 66);
            lv_obj_add_event_cb(obj, action_alarm_hour_min_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "HRS -");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 172, 106);
            lv_obj_set_size(obj, 130, 66);
            lv_obj_add_event_cb(obj, action_alarm_minutes_plus_action, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, action_alarm_minutes_plus_10_action, LV_EVENT_LONG_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "MIN +");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 172, 244);
            lv_obj_set_size(obj, 130, 66);
            lv_obj_add_event_cb(obj, action_alarm_minutes_min_action, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, action_alarm_minutes_min_10_action, LV_EVENT_LONG_PRESSED, (void *)0);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "MIN -");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 340, 12);
            lv_obj_set_size(obj, 120, 58);
            lv_obj_add_event_cb(obj, action_alarm_back_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Back");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 24, 58);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "OFF");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 176, 58);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "ON");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 24, 8);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Alarm");
        }
        {
            // alarm_on_off
            lv_obj_t *obj = lv_switch_create(parent_obj);
            objects.alarm_on_off = obj;
            lv_obj_set_pos(obj, 86, 52);
            lv_obj_set_size(obj, 76, 38);
            lv_obj_add_event_cb(obj, event_handler_cb_alarm_alarm_on_off, LV_EVENT_ALL, 0);
        }
        {
            // alarm_vol_up
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.alarm_vol_up = obj;
            lv_obj_set_pos(obj, 330, 106);
            lv_obj_set_size(obj, 130, 66);
            lv_obj_add_event_cb(obj, action_alarm_vol_up_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "VOL +");
                }
            }
        }
        {
            // alarm_vol_down
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.alarm_vol_down = obj;
            lv_obj_set_pos(obj, 330, 244);
            lv_obj_set_size(obj, 130, 66);
            lv_obj_add_event_cb(obj, action_alarm_vol_down_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "VOL -");
                }
            }
        }
        {
            // alarm_alarm_volume
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.alarm_alarm_volume = obj;
            lv_obj_set_pos(obj, 364, 179);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_60, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xe12727), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
    }
    
    tick_screen_alarm();
}

void tick_screen_alarm() {
    {
        const char *new_val = get_var_text_alarm_time();
        const char *cur_val = lv_label_get_text(objects.alarm_alarm_time);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.alarm_alarm_time;
            lv_label_set_text(objects.alarm_alarm_time, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_alarm_set();
        bool cur_val = lv_obj_has_state(objects.alarm_on_off, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.alarm_on_off;
            if (new_val) {
                lv_obj_add_state(objects.alarm_on_off, LV_STATE_CHECKED);
            } else {
                lv_obj_remove_state(objects.alarm_on_off, LV_STATE_CHECKED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_alarm_volume();
        const char *cur_val = lv_label_get_text(objects.alarm_alarm_volume);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.alarm_alarm_volume;
            lv_label_set_text(objects.alarm_alarm_volume, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 20, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Alarm:");
        }
        {
            // main_time
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_time = obj;
            lv_obj_set_pos(obj, 31, 190);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_main_time_action, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_large, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xc61c1c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // main_alarm
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_alarm = obj;
            lv_obj_set_pos(obj, 20, 36);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_main_alarm_action, LV_EVENT_CLICKED, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_60, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xc61c1c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // main_radio_station
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_radio_station = obj;
            lv_obj_set_pos(obj, 20, 110);
            lv_obj_set_size(obj, 290, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
            lv_obj_add_event_cb(obj, action_main_radio_action, LV_EVENT_CLICKED, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // main_snooze
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_snooze = obj;
            lv_obj_set_pos(obj, 322, 36);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_event_cb(obj, action_main_snooze_action, LV_EVENT_CLICKED, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_60, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xc61c1c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_letter_space(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 330, 10);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Snooze:");
        }
        {
            // main_alarm_set
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_alarm_set = obj;
            lv_obj_set_pos(obj, 168, 46);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // main_radio_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_radio_title = obj;
            lv_obj_set_pos(obj, 20, 146);
            lv_obj_set_size(obj, 440, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 214, 8);
            lv_obj_set_size(obj, 92, 46);
            lv_obj_add_event_cb(obj, action_main_alarm_off, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "off");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 322, 94);
            lv_obj_set_size(obj, 148, 48);
            lv_obj_add_event_cb(obj, action_main_alarm_snooze, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Snooze");
                }
            }
        }
        {
            // main_alarm_level
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_alarm_level = obj;
            lv_obj_set_pos(obj, 94, 15);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_14, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // main_seconds
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_seconds = obj;
            lv_obj_set_pos(obj, 444, 288);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_small, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xc61c1c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // main_snooze_symbol
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.main_snooze_symbol = obj;
            lv_obj_set_pos(obj, 165, 12);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // main_radio_button
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.main_radio_button = obj;
            lv_obj_set_pos(obj, 214, 60);
            lv_obj_set_size(obj, 92, 38);
            lv_obj_add_event_cb(obj, action_main_radio_toggle, LV_EVENT_PRESSED, (void *)0);
            lv_obj_add_event_cb(obj, event_handler_cb_main_main_radio_button, LV_EVENT_ALL, 0);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x45525e), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2e9e44), LV_PART_MAIN | LV_STATE_CHECKED);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "radio");
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
    {
        const char *new_val = get_var_text_time();
        const char *cur_val = lv_label_get_text(objects.main_time);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_time;
            lv_label_set_text(objects.main_time, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_alarm_time();
        const char *cur_val = lv_label_get_text(objects.main_alarm);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_alarm;
            lv_label_set_text(objects.main_alarm, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_radio_station();
        const char *cur_val = lv_label_get_text(objects.main_radio_station);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_radio_station;
            lv_label_set_text(objects.main_radio_station, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_snooze();
        const char *cur_val = lv_label_get_text(objects.main_snooze);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_snooze;
            lv_label_set_text(objects.main_snooze, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_alarm_symbol();
        const char *cur_val = lv_label_get_text(objects.main_alarm_set);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_alarm_set;
            lv_label_set_text(objects.main_alarm_set, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_radio_title();
        const char *cur_val = lv_label_get_text(objects.main_radio_title);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_radio_title;
            lv_label_set_text(objects.main_radio_title, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_alarm_level();
        const char *cur_val = lv_label_get_text(objects.main_alarm_level);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_alarm_level;
            lv_label_set_text(objects.main_alarm_level, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_seconds();
        const char *cur_val = lv_label_get_text(objects.main_seconds);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_seconds;
            lv_label_set_text(objects.main_seconds, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_snooze_symbol();
        const char *cur_val = lv_label_get_text(objects.main_snooze_symbol);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.main_snooze_symbol;
            lv_label_set_text(objects.main_snooze_symbol, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_radio_enabled();
        bool cur_val = lv_obj_has_state(objects.main_radio_button, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.main_radio_button;
            if (new_val) {
                lv_obj_add_state(objects.main_radio_button, LV_STATE_CHECKED);
            } else {
                lv_obj_remove_state(objects.main_radio_button, LV_STATE_CHECKED);
            }
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_snooze() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.snooze = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    {
        lv_obj_t *parent_obj = obj;
        {
            // snooze_snooze_time
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.snooze_snooze_time = obj;
            lv_obj_set_pos(obj, 100, 76);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_60, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xc61c1c), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // snooze_btn_min_plus
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.snooze_btn_min_plus = obj;
            lv_obj_set_pos(obj, 100, 148);
            lv_obj_set_size(obj, 180, 70);
            lv_obj_add_event_cb(obj, action_snooze_minutes_plus_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // snooze_min_plus
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.snooze_min_plus = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "MIN +");
                }
            }
        }
        {
            // snooze_btn_min_min
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.snooze_btn_min_min = obj;
            lv_obj_set_pos(obj, 100, 234);
            lv_obj_set_size(obj, 180, 70);
            lv_obj_add_event_cb(obj, action_snooze_minutes_min_action, LV_EVENT_PRESSED, (void *)0);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "MIN -");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 100, 20);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Snooze");
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 340, 12);
            lv_obj_set_size(obj, 120, 58);
            lv_obj_add_event_cb(obj, action_snooze_back_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Back");
                }
            }
        }
    }
    
    tick_screen_snooze();
}

void tick_screen_snooze() {
    {
        const char *new_val = get_var_text_snooze();
        const char *cur_val = lv_label_get_text(objects.snooze_snooze_time);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.snooze_snooze_time;
            lv_label_set_text(objects.snooze_snooze_time, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_settings() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.settings = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    {
        lv_obj_t *parent_obj = obj;
        {
            // settings_slider_backlight
            lv_obj_t *obj = lv_slider_create(parent_obj);
            objects.settings_slider_backlight = obj;
            lv_obj_set_pos(obj, 60, 228);
            lv_obj_set_size(obj, 360, 40);
            lv_slider_set_range(obj, 1, 100);
            lv_slider_set_value(obj, 25, LV_ANIM_OFF);
            lv_obj_add_event_cb(obj, action_settings_backlight_action, LV_EVENT_PRESSED, (void *)0);
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 340, 12);
            lv_obj_set_size(obj, 120, 58);
            lv_obj_add_event_cb(obj, action_snooze_back_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Back");
                }
            }
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 60, 170);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Intensity");
        }
    }
    
    tick_screen_settings();
}

void tick_screen_settings() {
}

void create_screen_radio() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.radio = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 340, 12);
            lv_obj_set_size(obj, 120, 58);
            lv_obj_add_event_cb(obj, action_snooze_back_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_24, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Back");
                }
            }
        }
        {
            // radio_vol_up
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.radio_vol_up = obj;
            lv_obj_set_pos(obj, 320, 232);
            lv_obj_set_size(obj, 140, 70);
            lv_obj_add_event_cb(obj, action_radio_vol_up_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "VOL +");
                }
            }
        }
        {
            // radio_vol_down
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.radio_vol_down = obj;
            lv_obj_set_pos(obj, 24, 232);
            lv_obj_set_size(obj, 140, 70);
            lv_obj_add_event_cb(obj, action_radio_vol_down_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 1, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "VOL -");
                }
            }
        }
        {
            // alarm_alarm_volume_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.alarm_alarm_volume_1 = obj;
            lv_obj_set_pos(obj, 210, 238);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_lcd_60, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xe12727), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            // radio_station
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.radio_station = obj;
            lv_obj_set_pos(obj, 24, 112);
            lv_obj_set_size(obj, 436, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_length(obj, 300, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 24, 14);
            lv_obj_set_size(obj, 110, 70);
            lv_obj_add_event_cb(obj, action_radio_station_prev_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "<<");
                }
            }
        }
        {
            lv_obj_t *obj = lv_button_create(parent_obj);
            lv_obj_set_pos(obj, 154, 14);
            lv_obj_set_size(obj, 110, 70);
            lv_obj_add_event_cb(obj, action_radio_station_next_action, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, ">>");
                }
            }
        }
        {
            // radio_title
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.radio_title = obj;
            lv_obj_set_pos(obj, 24, 158);
            lv_obj_set_size(obj, 436, LV_SIZE_CONTENT);
            lv_label_set_long_mode(obj, LV_LABEL_LONG_SCROLL_CIRCULAR);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
    }
    
    tick_screen_radio();
}

void tick_screen_radio() {
    {
        const char *new_val = get_var_text_radio_volume();
        const char *cur_val = lv_label_get_text(objects.alarm_alarm_volume_1);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.alarm_alarm_volume_1;
            lv_label_set_text(objects.alarm_alarm_volume_1, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_radio_station();
        const char *cur_val = lv_label_get_text(objects.radio_station);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.radio_station;
            lv_label_set_text(objects.radio_station, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_text_radio_title();
        const char *cur_val = lv_label_get_text(objects.radio_title);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.radio_title;
            lv_label_set_text(objects.radio_title, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

void create_screen_boot() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.boot = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 480, 320);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 50, 90);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Connecting to wifi");
        }
        {
            lv_obj_t *obj = lv_bar_create(parent_obj);
            lv_obj_set_pos(obj, 50, 140);
            lv_obj_set_size(obj, 380, 42);
            lv_bar_set_range(obj, 0, 120);
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.obj0 = obj;
            lv_obj_set_pos(obj, 50, 206);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "");
        }
    }
    
    tick_screen_boot();
}

void tick_screen_boot() {
    {
        const char *new_val = get_var_boot_ip_text();
        const char *cur_val = lv_label_get_text(objects.obj0);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.obj0;
            lv_label_set_text(objects.obj0, new_val);
            tick_value_change_obj = NULL;
        }
    }
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_alarm,
    tick_screen_main,
    tick_screen_snooze,
    tick_screen_settings,
    tick_screen_radio,
    tick_screen_boot,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 6) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
    { "LCD_60", &ui_font_lcd_60 },
    { "LCD_LARGE", &ui_font_lcd_large },
    { "LCD_SMALL", &ui_font_lcd_small },
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_alarm();
    create_screen_main();
    create_screen_snooze();
    create_screen_settings();
    create_screen_radio();
    create_screen_boot();
}