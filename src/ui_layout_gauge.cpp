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
#if defined(ENABLE_LVGL)

// Layout 6: gauge. One layout for all screen sizes; positions and fonts are
// derived from the active display size (designed on 240x240, scaled by height).

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <ui_layout_internal.hpp>

// Digits-only 54 px font (only built for the 240x240 and 800x480 layouts),
// see lv_font_montserrat_54_digits.c. Only the 800x480 gauge uses it.
#if defined(UI_LAYOUT_800X480)
LV_FONT_DECLARE(lv_font_montserrat_54_digits);
#define GAUGE_BIG_VALUE_FONT (&lv_font_montserrat_54_digits)
#else
#define GAUGE_BIG_VALUE_FONT (&lv_font_montserrat_28)
#endif

/**
 * Setup layout 6 (gauge): a 270 degree arc shows where the current
 * gravity/pressure sits between the configured min and max, with the value in
 * the middle of the arc. Arc styling follows the Cuckoo Pi dashboard ring.
 */
void ui_layout_6_setup(void) {
  lv_obj_t* scr = lv_scr_act();
  if (!scr) return;

  ui_theme_colors_t tc = ui_get_theme_colors(
      g_state.flg_darkmode ? UI_THEME_DARK : UI_THEME_LIGHT);

  const int32_t w = lv_obj_get_width(scr);
  const int32_t h = lv_obj_get_height(scr);
  const int32_t k = h >= 400 ? 2 : 1;  // 1 = 240 px high, 2 = 480 px high

  // Fonts: the 28 px font is large enough on small screens, large screens
  // use the 54 px digits font for the value.
  const lv_font_t* f_hdr = k > 1 ? &lv_font_montserrat_28 : &lv_font_montserrat_14;
  const lv_font_t* f_val = k > 1 ? GAUGE_BIG_VALUE_FONT : &lv_font_montserrat_28;
  const lv_font_t* f_unit = k > 1 ? &lv_font_montserrat_28 : &lv_font_montserrat_20;
  const lv_font_t* f_small = k > 1 ? &lv_font_montserrat_20 : &lv_font_montserrat_12;
  const lv_font_t* f_foot = k > 1 ? &lv_font_montserrat_28 : &lv_font_montserrat_14;

  // Header: name (left), index (center) and battery percentage (right)
  g_state.lbl_name = create_label(scr, "", 12 * k, 4 * k, w / 2, 20 * k,
                                  LV_TEXT_ALIGN_LEFT, tc.text, f_hdr);
  lv_label_set_long_mode(g_state.lbl_name, LV_LABEL_LONG_CLIP);
  g_state.lbl_index = create_label(scr, "", w / 2 + 16 * k, 4 * k, 44 * k,
                                   20 * k, LV_TEXT_ALIGN_CENTER, tc.text, f_hdr);
  g_state.lbl_battery = create_label(scr, "", w - 56 * k, 4 * k, 48 * k, 20 * k,
                                     LV_TEXT_ALIGN_RIGHT, tc.text, f_hdr);

  // Gauge arc: 270 degree sweep, open at the bottom, sized to the free area
  // between header and footer.
  int32_t a = w - 20 * k;
  if (a > h - 70 * k) a = h - 70 * k;
  const int32_t ax = (w - a) / 2;
  const int32_t ay = 26 * k;
  const int32_t cy = ay + a / 2;
  const int32_t arc_w = 12 * k;

  g_state.wid_gauge_arc = lv_arc_create(scr);
  lv_obj_set_pos(g_state.wid_gauge_arc, ax, ay);
  lv_obj_set_size(g_state.wid_gauge_arc, a, a);
  lv_arc_set_range(g_state.wid_gauge_arc, 0, 100);
  lv_arc_set_rotation(g_state.wid_gauge_arc, 135);
  lv_arc_set_bg_angles(g_state.wid_gauge_arc, 0, 270);
  lv_arc_set_value(g_state.wid_gauge_arc, 0);
  lv_obj_set_style_arc_color(g_state.wid_gauge_arc, tc.border, LV_PART_MAIN);
  lv_obj_set_style_arc_width(g_state.wid_gauge_arc, arc_w, LV_PART_MAIN);
  lv_obj_set_style_arc_color(g_state.wid_gauge_arc, tc.battery_good,
                             LV_PART_INDICATOR);
  lv_obj_set_style_arc_width(g_state.wid_gauge_arc, arc_w, LV_PART_INDICATOR);
  lv_obj_remove_style(g_state.wid_gauge_arc, NULL, LV_PART_KNOB);
  lv_obj_clear_flag(g_state.wid_gauge_arc, LV_OBJ_FLAG_CLICKABLE);

  // Value in the middle of the arc, unit and age below it
  const int32_t iw = a * 82 / 100;  // usable width inside the ring
  const int32_t ix = (w - iw) / 2;
  const int32_t vh = k > 1 ? 62 : 34;  // value label height (font dependent)
  g_state.lbl_measurement = create_label(scr, "", ix, cy - vh / 2 - 10 * k, iw,
                                         vh, LV_TEXT_ALIGN_CENTER, tc.text,
                                         f_val);
  lv_label_set_long_mode(g_state.lbl_measurement, LV_LABEL_LONG_CLIP);
  g_state.lbl_type = create_label(scr, "", ix, cy + vh / 2 - 8 * k, iw, 24 * k,
                                  LV_TEXT_ALIGN_CENTER, tc.text, f_unit);
  g_state.lbl_time = create_label(scr, "", ix, cy + vh / 2 + 20 * k, iw, 16 * k,
                                  LV_TEXT_ALIGN_CENTER, tc.text, f_small);

  // Range labels at the two open ends of the arc
  g_state.lbl_range_min = create_label(scr, "", ax - 7 * k, ay + a - 6 * k,
                                       60 * k, 16 * k, LV_TEXT_ALIGN_LEFT,
                                       tc.text, f_small);
  g_state.lbl_range_max = create_label(scr, "", ax + a - 53 * k, ay + a - 6 * k,
                                       60 * k, 16 * k, LV_TEXT_ALIGN_RIGHT,
                                       tc.text, f_small);

  // Temperature and signal strength, then status footer
  g_state.lbl_temp = create_label(scr, "", 10 * k, h - 36 * k, w / 2 - 10 * k,
                                  20 * k, LV_TEXT_ALIGN_LEFT, tc.text, f_foot);
  g_state.lbl_rssi = create_label(scr, "", w / 2, h - 36 * k, w / 2 - 10 * k,
                                  20 * k, LV_TEXT_ALIGN_RIGHT, tc.text, f_foot);
  g_state.lbl_status = create_label(scr, "", 10 * k, h - 16 * k, w - 20 * k,
                                    16 * k, LV_TEXT_ALIGN_CENTER, tc.text,
                                    f_small);
  lv_label_set_long_mode(g_state.lbl_status, LV_LABEL_LONG_CLIP);
}

/**
 * Layout 6 loop handler: update the labels and move the gauge arc.
 *
 * The arc position is derived from the displayed value and the range strings
 * (same units), since g_state.measurement uses a different scale.
 */
void ui_layout_6_loop(void) {
  if (g_state.lbl_name) lv_label_set_text(g_state.lbl_name, g_state.data_name);
  if (g_state.lbl_index) {
    lv_label_set_text(g_state.lbl_index, g_state.data_index);
  }
  if (g_state.lbl_battery) {
    lv_label_set_text(g_state.lbl_battery, g_state.data_battery_percentage);
  }
  if (g_state.lbl_temp) lv_label_set_text(g_state.lbl_temp, g_state.data_temp);
  if (g_state.lbl_rssi) lv_label_set_text(g_state.lbl_rssi, g_state.data_rssi);
  if (g_state.lbl_time) {
    lv_label_set_text(g_state.lbl_time, g_state.data_time_ago);
  }
  if (g_state.lbl_status) {
    lv_label_set_text(g_state.lbl_status, g_state.data_status);
  }

  // Default range matches gravitymon_gateway_init_common (1.000 - 1.100)
  float lo = g_state.data_measurement_min[0] ? atof(g_state.data_measurement_min)
                                             : 1.0f;
  float hi = g_state.data_measurement_max[0] ? atof(g_state.data_measurement_max)
                                             : 1.1f;
  if (g_state.lbl_range_min) {
    lv_label_set_text(g_state.lbl_range_min, g_state.data_measurement_min[0]
                                                 ? g_state.data_measurement_min
                                                 : "1.000");
  }
  if (g_state.lbl_range_max) {
    lv_label_set_text(g_state.lbl_range_max, g_state.data_measurement_max[0]
                                                 ? g_state.data_measurement_max
                                                 : "1.100");
  }

  // Value on its own, unit in the label below it
  char value[sizeof(g_state.data_measurement)];
  snprintf(value, sizeof(value), "%s", g_state.data_measurement);
  const char* unit = "";
  char* space = strchr(value, ' ');
  if (space) {
    *space = '\0';
    unit = space + 1;
  }
  if (g_state.lbl_measurement) {
    lv_label_set_text(g_state.lbl_measurement, value[0] ? value : "--");
  }
  if (g_state.lbl_type) lv_label_set_text(g_state.lbl_type, unit);

  if (g_state.wid_gauge_arc) {
    int pct = 0;
    if (value[0] && hi > lo) {
      float f = (static_cast<float>(atof(value)) - lo) / (hi - lo) * 100.0f;
      pct = f < 0 ? 0 : (f > 100 ? 100 : static_cast<int>(f + 0.5f));
    }
    lv_arc_set_value(g_state.wid_gauge_arc, pct);
  }
}

#endif  // ENABLE_LVGL

// EOF
