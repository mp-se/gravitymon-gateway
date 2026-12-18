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
#if defined(ENABLE_LVGL) && defined(UI_LAYOUT_240X240)

// Layouts 4 and 5 for square 240x240 panels (Waveshare ESP32-S3-LCD-1.54).

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <ui_layout_internal.hpp>

// Digits-only 54 px font, see lv_font_montserrat_54_digits.c
LV_FONT_DECLARE(lv_font_montserrat_54_digits);

// ── 240×240 layouts (square panels, e.g. Waveshare ESP32-S3-LCD-1.54) ────────

/** Apply the common box styling used by the 240x240 layouts. */
static void style_box_240(lv_obj_t* lbl, lv_color_t bg, lv_opa_t opa,
                          int32_t radius, int32_t pad_top, int32_t pad_bottom,
                          lv_color_t border) {
  lv_obj_set_style_border_color(lbl, border, 0);
  lv_obj_set_style_border_width(lbl, 0, 0);
  lv_obj_set_style_radius(lbl, radius, 0);
  lv_obj_set_style_bg_color(lbl, bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(lbl, opa, LV_PART_MAIN);
  lv_obj_set_style_pad_top(lbl, pad_top, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(lbl, pad_bottom, LV_PART_MAIN);
}

/**
 * Setup layout 4 (dashboard, 240x240): header, one big gravity value,
 * temperature + signal strength and a status footer. Ported from the
 * Cuckoo Pi hydrometer page.
 */
void ui_layout_4_setup(void) {
  lv_obj_t* scr = lv_scr_act();
  if (!scr) return;

  ui_theme_colors_t tc = ui_get_theme_colors(
      g_state.flg_darkmode ? UI_THEME_DARK : UI_THEME_LIGHT);

  // Header: name (left), index and battery percentage (right)
  g_state.lbl_name = create_label(scr, "", 12, 6, 120, 20, LV_TEXT_ALIGN_LEFT,
                                  tc.text, &lv_font_montserrat_14);
  lv_label_set_long_mode(g_state.lbl_name, LV_LABEL_LONG_CLIP);

  g_state.lbl_index = create_label(scr, "", 136, 6, 44, 20,
                                   LV_TEXT_ALIGN_CENTER, tc.text,
                                   &lv_font_montserrat_14);

  g_state.lbl_battery = create_label(scr, "", 184, 6, 48, 20,
                                     LV_TEXT_ALIGN_RIGHT, tc.text,
                                     &lv_font_montserrat_14);

  lv_obj_t* divider = lv_obj_create(scr);
  lv_obj_remove_style_all(divider);
  lv_obj_set_pos(divider, 10, 29);
  lv_obj_set_size(divider, 220, 1);
  lv_obj_set_style_bg_color(divider, tc.border, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(divider, LV_OPA_COVER, LV_PART_MAIN);

  // Big gravity / pressure value with the unit underneath
  g_state.lbl_measurement = create_label(
      scr, "", 12, 46, 216, 62, LV_TEXT_ALIGN_CENTER, tc.text,
      &lv_font_montserrat_54_digits);
  lv_label_set_long_mode(g_state.lbl_measurement, LV_LABEL_LONG_CLIP);

  g_state.lbl_type = create_label(scr, "", 12, 112, 216, 24,
                                  LV_TEXT_ALIGN_CENTER, tc.text,
                                  &lv_font_montserrat_20);

  lv_obj_t* divider2 = lv_obj_create(scr);
  lv_obj_remove_style_all(divider2);
  lv_obj_set_pos(divider2, 18, 146);
  lv_obj_set_size(divider2, 204, 1);
  lv_obj_set_style_bg_color(divider2, tc.border, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(divider2, LV_OPA_COVER, LV_PART_MAIN);

  // Temperature and signal strength
  g_state.lbl_temp = create_label(scr, "", 22, 158, 105, 24, LV_TEXT_ALIGN_LEFT,
                                  tc.text, &lv_font_montserrat_20);
  g_state.lbl_rssi = create_label(scr, "", 139, 158, 90, 24,
                                  LV_TEXT_ALIGN_LEFT, tc.text,
                                  &lv_font_montserrat_20);

  // Footer: time since last update and gateway status (IP)
  g_state.lbl_time = create_label(scr, "", 10, 194, 220, 18,
                                  LV_TEXT_ALIGN_CENTER, tc.text,
                                  &lv_font_montserrat_12);
  g_state.lbl_status = create_label(scr, "", 10, 214, 220, 20,
                                    LV_TEXT_ALIGN_CENTER, tc.text,
                                    &lv_font_montserrat_14);
  lv_label_set_long_mode(g_state.lbl_status, LV_LABEL_LONG_CLIP);
}

/**
 * Setup layout 5 (large value, 240x240): same content as layout 1 with the
 * battery indicator and rows narrowed to fit a 240 px wide panel.
 */
void ui_layout_5_setup(void) {
  lv_obj_t* scr = lv_scr_act();
  if (!scr) return;

  ui_theme_colors_t tc = ui_get_theme_colors(
      g_state.flg_darkmode ? UI_THEME_DARK : UI_THEME_LIGHT);

  g_state.lbl_name = create_label(scr, "", 5, 5, 170, 47, LV_TEXT_ALIGN_LEFT,
                                  tc.text, &lv_font_montserrat_20);
  style_box_240(g_state.lbl_name, tc.panel_alt_bg, LV_OPA_80, 8, 12, 12,
                tc.border);

  g_state.wid_battery_canvas =
      create_battery_indicator(scr, 180, 5, g_state.battery_percentage);
  if (g_state.wid_battery_canvas) {
    lv_obj_set_style_border_color(g_state.wid_battery_canvas, tc.border, 0);
    lv_obj_set_style_border_width(g_state.wid_battery_canvas, 0, 0);
    lv_obj_set_style_radius(g_state.wid_battery_canvas, 6, 0);
  }

  g_state.lbl_index = create_label(scr, "", 180, 32, 55, 20,
                                   LV_TEXT_ALIGN_CENTER, tc.text,
                                   &lv_font_montserrat_14);
  style_box_240(g_state.lbl_index, tc.muted_bg, LV_OPA_80, 6, 2, 2, tc.border);

  g_state.lbl_measurement = create_label(
      scr, "", 5, 61, 230, 50, LV_TEXT_ALIGN_CENTER, tc.text,
      &lv_font_montserrat_28);
  style_box_240(g_state.lbl_measurement, tc.panel_bg, LV_OPA_80, 12, 10, 0,
                tc.border);

  g_state.lbl_temp = create_label(scr, "", 5, 126, 230, 29,
                                  LV_TEXT_ALIGN_CENTER, tc.text,
                                  &lv_font_montserrat_20);
  style_box_240(g_state.lbl_temp, tc.panel_alt_bg, LV_OPA_80, 10, 4, 0,
                tc.border);

  lv_obj_t** row_labels[] = {&g_state.lbl_time, &g_state.lbl_rssi,
                             &g_state.lbl_type, &g_state.lbl_source};
  for (int i = 0; i < 4; i++) {
    const int32_t x = (i % 2) ? 123 : 5;
    const int32_t y = (i < 2) ? 165 : 192;
    *row_labels[i] = create_label(scr, "", x, y, 112, 22, LV_TEXT_ALIGN_CENTER,
                                  tc.text, &lv_font_montserrat_12);
    style_box_240(*row_labels[i], tc.muted_bg, LV_OPA_70, 8, 2, 2, tc.border);
  }

  g_state.lbl_status = create_label(scr, "", 0, 219, 240, 21,
                                    LV_TEXT_ALIGN_CENTER, tc.text,
                                    &lv_font_montserrat_12);
  style_box_240(g_state.lbl_status, tc.status_bg, LV_OPA_60, 0, 0, 0,
                tc.border);
}

/**
 * Layout 4 loop handler: push cached strings into visible labels.
 *
 * This function is intended to be called from the LVGL main/background
 * thread to update on-screen content from the `g_state` buffers.
 */
void ui_layout_4_loop(void) {
  if (g_state.lbl_name) {
    lv_label_set_text(g_state.lbl_name, g_state.data_name);
  }
  if (g_state.lbl_index) {
    lv_label_set_text(g_state.lbl_index, g_state.data_index);
  }
  if (g_state.lbl_temp) {
    lv_label_set_text(g_state.lbl_temp, g_state.data_temp);
  }
  if (g_state.lbl_rssi) {
    lv_label_set_text(g_state.lbl_rssi, g_state.data_rssi);
  }
  if (g_state.lbl_battery) {
    lv_label_set_text(g_state.lbl_battery, g_state.data_battery_percentage);
  }

  // The big font only has digits, '.' and '-', so the value is shown on its
  // own ("1.05") and the unit ("SG") goes in the label below it.
  if (g_state.lbl_measurement) {
    char value[sizeof(g_state.data_measurement)];
    snprintf(value, sizeof(value), "%s", g_state.data_measurement);
    const char* unit = "";
    char* space = strchr(value, ' ');
    if (space) {
      *space = '\0';
      unit = space + 1;
    }
    lv_label_set_text(g_state.lbl_measurement, value[0] ? value : "--");
    if (g_state.lbl_type) {
      lv_label_set_text(g_state.lbl_type, unit);
    }
  }

  if (g_state.lbl_time) {
    lv_label_set_text(g_state.lbl_time, g_state.data_time_ago);
  }
  if (g_state.lbl_status) {
    lv_label_set_text(g_state.lbl_status, g_state.data_status);
  }
}

/**
 * Layout 5 loop handler
 */
void ui_layout_5_loop(void) {
  if (g_state.lbl_name) {
    lv_label_set_text(g_state.lbl_name, g_state.data_name);
  }
  if (g_state.lbl_index) {
    lv_label_set_text(g_state.lbl_index, g_state.data_index);
  }
  if (g_state.wid_battery_canvas) {
    lv_obj_del(g_state.wid_battery_canvas);
  }
  // Create battery canbas
  g_state.wid_battery_canvas = create_battery_indicator(
      lv_scr_act(), 180, 5, g_state.battery_percentage);

  if (g_state.lbl_measurement) {
    lv_label_set_text(g_state.lbl_measurement, g_state.data_measurement);
  }
  if (g_state.lbl_temp) {
    lv_label_set_text(g_state.lbl_temp, g_state.data_temp);
  }
  if (g_state.lbl_time) {
    lv_label_set_text(g_state.lbl_time, g_state.data_time_ago);
  }
  if (g_state.lbl_rssi) {
    lv_label_set_text(g_state.lbl_rssi, g_state.data_rssi);
  }
  if (g_state.lbl_type) {
    lv_label_set_text(g_state.lbl_type, g_state.data_type);
  }
  if (g_state.lbl_source) {
    lv_label_set_text(g_state.lbl_source, g_state.data_source);
  }
  if (g_state.lbl_status) {
    lv_label_set_text(g_state.lbl_status, g_state.data_status);
  }
}

#endif  // ENABLE_LVGL && UI_LAYOUT_240X240

// EOF
