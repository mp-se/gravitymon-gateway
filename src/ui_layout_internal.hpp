/*
 * GravityMon Gateway
 * Copyright (c) 2021-2026 Magnus
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */
#ifndef SRC_UI_LAYOUT_INTERNAL_HPP_
#define SRC_UI_LAYOUT_INTERNAL_HPP_

#if defined(ENABLE_LVGL)

#include <stdint.h>

#include <ui_helpers.hpp>

// Layouts are compiled per display type. Select them with build flags:
//   UI_LAYOUT_320X240  layouts 0/1  (ILI9341/ST7789 320x240)
//   UI_LAYOUT_800X480  layouts 2/3  (RGB panel 800x480)
//   UI_LAYOUT_240X240  layouts 4/5  (square 240x240)
// Layout 6 (gauge) is always available and adapts to the screen size.
// More than one can be enabled; the layout manager picks by screen width.
#if !defined(UI_LAYOUT_320X240) && !defined(UI_LAYOUT_800X480) && \
    !defined(UI_LAYOUT_240X240)
#define UI_LAYOUT_320X240 1
#endif

/**
 * UI state structure - matching hardware layout
 */
typedef struct {
  // Display labels
  lv_obj_t* lbl_name;
  lv_obj_t* lbl_index;
  lv_obj_t* lbl_temp;
  lv_obj_t* lbl_measurement;  // Gravity or Pressure
  lv_obj_t* lbl_battery;
  lv_obj_t* lbl_time;
  lv_obj_t* lbl_status;
  lv_obj_t* lbl_rssi;
  lv_obj_t* lbl_type;
  lv_obj_t* lbl_source;
  lv_obj_t* lbl_history[5];

  lv_obj_t* wid_battery_canvas;  // Battery indicator canvas
  lv_obj_t* wid_gauge_arc;       // Gravity gauge arc (layout 6)
  lv_obj_t* lbl_range_min;       // Gauge range labels (layout 6)
  lv_obj_t* lbl_range_max;

  // Data buffers
  char data_name[30];
  char data_index[10];
  char data_temp[30];
  char data_measurement[20];  // Gravity or Pressure
  int16_t measurement_min;    // Gravity or Pressure
  int16_t measurement_max;    // Gravity or Pressure
  int32_t measurement;        // Gravity or Pressure
  char data_time[30];
  char data_time_ago[20];
  char data_rssi[20];
  char data_type[20];
  char data_source[30];
  char data_status[64];
  char data_history[5][64];
  char data_battery_voltage[10];
  char data_battery_percentage[10];
  int8_t battery_percentage;

  char data_measurement_min[32];  // Gravity or Pressure
  char data_measurement_max[32];

  // Theme state
  bool flg_darkmode;
  bool flg_last_darkmode;

  // Style storage - only for complex objects that need persistent styles
  struct {
    /* layout 1 styles removed */
  } styles;
} gravitymon_state_t;

// Shared UI state and helpers, owned by ui_gravitymon_gateway.cpp.
extern gravitymon_state_t g_state;

lv_obj_t* create_label(lv_obj_t* parent, const char* text, int32_t x, int32_t y,
                       int32_t w, int32_t h, lv_text_align_t align,
                       lv_color_t color, const lv_font_t* font);
lv_obj_t* create_battery_indicator(lv_obj_t* parent, int32_t x, int32_t y,
                                   uint8_t percentage);

// Each layout provides a setup function (create widgets) and a loop function
// (push cached strings into the widgets).
#if defined(UI_LAYOUT_320X240)
void ui_layout_0_setup(void);
void ui_layout_0_loop(void);
void ui_layout_1_setup(void);
void ui_layout_1_loop(void);
#endif
#if defined(UI_LAYOUT_800X480)
void ui_layout_2_setup(void);
void ui_layout_2_loop(void);
void ui_layout_3_setup(void);
void ui_layout_3_loop(void);
#endif
#if defined(UI_LAYOUT_240X240)
void ui_layout_4_setup(void);
void ui_layout_4_loop(void);
void ui_layout_5_setup(void);
void ui_layout_5_loop(void);
#endif
// Layout 6 (gauge) is shared by all screen sizes.
void ui_layout_6_setup(void);
void ui_layout_6_loop(void);

#endif  // ENABLE_LVGL

#endif  // SRC_UI_LAYOUT_INTERNAL_HPP_

// EOF
