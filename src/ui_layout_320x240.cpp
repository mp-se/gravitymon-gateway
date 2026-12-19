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
#if defined(ENABLE_LVGL) && defined(UI_LAYOUT_320X240)

// Layouts 0 and 1 for 320x240 panels.

#include <string.h>

#include <ui_layout_internal.hpp>

/**
 * Setup layout 0 (compact): creates a dense layout with many text elements.
 *
 * This function constructs the labels, history list, and navigation
 * buttons used for the compact view.
 */
void ui_layout_0_setup(void) {
  lv_obj_t* scr = lv_scr_act();
  if (!scr) return;

  ui_theme_colors_t theme_colors = ui_get_theme_colors(
      g_state.flg_darkmode ? UI_THEME_DARK : UI_THEME_LIGHT);

  // Device name (5, 5, 250, 36) - left aligned, 20pt font
  g_state.lbl_name = create_label(scr, "", 5, 5, 250, 34, LV_TEXT_ALIGN_CENTER,
                                  theme_colors.text, &lv_font_montserrat_20);
  lv_obj_set_style_border_color(g_state.lbl_name, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_name, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_name, 8, 0);
  lv_obj_set_style_bg_color(g_state.lbl_name, theme_colors.panel_alt_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_name, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_pad_top(g_state.lbl_name, 6, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_name, 4, LV_PART_MAIN);

  // Device index (260, 5, 54, 36) - center aligned, 16pt font
  g_state.lbl_index =
      create_label(scr, "", 260, 5, 54, 34, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_16);
  lv_obj_set_style_border_color(g_state.lbl_index, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_index, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_index, 6, 0);
  lv_obj_set_style_bg_color(g_state.lbl_index, theme_colors.muted_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_index, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_pad_top(g_state.lbl_index, 6, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_index, 4, LV_PART_MAIN);

  // First row: Gravity (left) and Temperature (right) - larger display
  g_state.lbl_measurement =
      create_label(scr, "", 5, 44, 150, 30, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_16);
  lv_obj_set_style_pad_top(g_state.lbl_measurement, 6, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_measurement, theme_colors.panel_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_measurement, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_measurement, theme_colors.border,
                                0);
  lv_obj_set_style_border_width(g_state.lbl_measurement, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_measurement, 12, 0);

  g_state.lbl_temp =
      create_label(scr, "", 165, 44, 150, 30, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_16);
  lv_obj_set_style_pad_top(g_state.lbl_temp, 6, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_temp, 4, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_temp, theme_colors.panel_alt_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_temp, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_temp, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_temp, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_temp, 10, 0);

  // Second row: Timestamp (left) and Voltage/Battery (right)
  g_state.lbl_time = create_label(scr, "", 5, 79, 150, 30, LV_TEXT_ALIGN_CENTER,
                                  theme_colors.text, &lv_font_montserrat_14);
  lv_obj_set_style_pad_top(g_state.lbl_time, 8, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_time, 4, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_time, theme_colors.muted_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_time, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_time, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_time, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_time, 6, 0);

  g_state.lbl_battery =
      create_label(scr, "", 165, 79, 150, 30, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_16);
  lv_obj_set_style_pad_top(g_state.lbl_battery, 4, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_battery, 2, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_battery, theme_colors.panel_alt_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_battery, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_battery, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_battery, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_battery, 6, 0);

  // Status bar (5, 219, 310, 18) - center aligned, 12pt font
  g_state.lbl_status =
      create_label(scr, "", 5, 219, 310, 18, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_12);
  lv_obj_set_style_bg_color(g_state.lbl_status, theme_colors.status_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_status, LV_OPA_60, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_status, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_status, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_status, 0, 0);

  // History items (5, 114+i*21, 310, 18) - left aligned, 12pt font
  for (int i = 0; i < 5; i++) {
    g_state.lbl_history[i] =
        create_label(scr, "", 5, 114 + (i * 21), 310, 18, LV_TEXT_ALIGN_LEFT,
                     theme_colors.text, &lv_font_montserrat_12);
  }
}

/**
 * Setup layout 1
 */
void ui_layout_1_setup(void) {
  lv_obj_t* scr = lv_scr_act();
  if (!scr) return;

  ui_theme_colors_t theme_colors = ui_get_theme_colors(
      g_state.flg_darkmode ? UI_THEME_DARK : UI_THEME_LIGHT);

  // Font styles are set directly on labels like chamber controller

  // Header: Device name on left (5, 5, 250, 36) - left aligned, 20pt font
  // Make header span from top of battery (y=5) to bottom of index (y=52) =>
  // height=47
  g_state.lbl_name = create_label(scr, "", 5, 5, 245, 47, LV_TEXT_ALIGN_LEFT,
                                  theme_colors.text, &lv_font_montserrat_20);
  // Center text vertically inside the taller header
  lv_obj_set_style_pad_top(g_state.lbl_name, 12, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_name, 12, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_name, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_name, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_name, 8, 0);
  lv_obj_set_style_bg_color(g_state.lbl_name, theme_colors.panel_alt_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_name, LV_OPA_80, LV_PART_MAIN);

  // Battery indicator (top-right, 260, 5) - 55px wide
  g_state.wid_battery_canvas =
      create_battery_indicator(scr, 260, 5, g_state.battery_percentage);
  if (g_state.wid_battery_canvas) {
    lv_obj_set_style_border_color(g_state.wid_battery_canvas,
                                  theme_colors.border, 0);
    lv_obj_set_style_border_width(g_state.wid_battery_canvas, 0, 0);
    lv_obj_set_style_radius(g_state.wid_battery_canvas, 6, 0);
  }

  // Device index/page indicator (295, 5, 25, 36) - center aligned, 12pt font
  g_state.lbl_index =
      create_label(scr, "", 260, 32, 55, 20, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_14);
  lv_obj_set_style_border_color(g_state.lbl_index, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_index, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_index, 6, 0);
  lv_obj_set_style_bg_color(g_state.lbl_index, theme_colors.muted_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_index, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_pad_top(g_state.lbl_index, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_index, 2, LV_PART_MAIN);

  // Large gravity display (centered, 60-130px vertically)
  g_state.lbl_measurement =
      create_label(scr, "", 10, 62, 300, 50, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_20);
  lv_obj_set_style_pad_top(g_state.lbl_measurement, 10, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_measurement, theme_colors.panel_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_measurement, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_measurement, theme_colors.border,
                                0);
  lv_obj_set_style_border_width(g_state.lbl_measurement, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_measurement, 12, 0);

  // Temperature row (140-165px, full width centered) - center aligned, 20pt
  // font
  g_state.lbl_temp =
      create_label(scr, "", 40, 126, 240, 29, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_20);
  lv_obj_set_style_pad_top(g_state.lbl_temp, 4, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_temp, theme_colors.panel_alt_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_temp, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_temp, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_temp, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_temp, 10, 0);

  // Updated layout with two rows for the fields
  // Row 1: Time (left) and RSSI (center)
  g_state.lbl_time =
      create_label(scr, "", 5, 165, 150, 22, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_12);
  lv_obj_set_style_pad_top(g_state.lbl_time, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_time, 2, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_time, theme_colors.muted_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_time, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_time, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_time, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_time, 8, 0);

  g_state.lbl_rssi =
      create_label(scr, "", 160, 165, 150, 22, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_12);
  lv_obj_set_style_pad_top(g_state.lbl_rssi, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_rssi, 2, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_rssi, theme_colors.muted_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_rssi, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_rssi, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_rssi, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_rssi, 8, 0);

  // Row 2: API type (left) and Source (right)
  g_state.lbl_type =
      create_label(scr, "", 5, 192, 150, 22, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_12);
  lv_obj_set_style_pad_top(g_state.lbl_type, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_type, 2, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_type, theme_colors.muted_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_type, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_type, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_type, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_type, 8, 0);

  g_state.lbl_source =
      create_label(scr, "", 160, 192, 150, 22, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_12);
  lv_obj_set_style_pad_top(g_state.lbl_source, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(g_state.lbl_source, 2, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_source, theme_colors.muted_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_source, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_source, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_source, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_source, 8, 0);

  // Measurement and Temperature fields moved up by 4px
  g_state.lbl_measurement =
      create_label(scr, "", 40, 61, 240, 50, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_28);
  lv_obj_set_style_pad_top(g_state.lbl_measurement, 10, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_measurement, theme_colors.panel_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_measurement, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_measurement, theme_colors.border,
                                0);
  lv_obj_set_style_border_width(g_state.lbl_measurement, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_measurement, 12, 0);

  g_state.lbl_temp =
      create_label(scr, "", 40, 126, 240, 29, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_20);
  lv_obj_set_style_pad_top(g_state.lbl_temp, 4, LV_PART_MAIN);
  lv_obj_set_style_bg_color(g_state.lbl_temp, theme_colors.panel_alt_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_temp, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_temp, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_temp, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_temp, 10, 0);

  // Status bar (fill bottom of screen) - center aligned, 12pt font
  g_state.lbl_status =
      create_label(scr, "", 0, 219, 320, 21, LV_TEXT_ALIGN_CENTER,
                   theme_colors.text, &lv_font_montserrat_12);
  lv_obj_set_style_bg_color(g_state.lbl_status, theme_colors.status_bg,
                            LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_status, LV_OPA_60, LV_PART_MAIN);
  lv_obj_set_style_border_color(g_state.lbl_status, theme_colors.border, 0);
  lv_obj_set_style_border_width(g_state.lbl_status, 0, 0);
  lv_obj_set_style_radius(g_state.lbl_status, 0,
                          0);  // No radius for full bottom bar
}

/**
 * Layout 0 loop handler: push cached strings into visible labels.
 *
 * This function is intended to be called from the LVGL main/background
 * thread to update on-screen content from the `g_state` buffers.
 */
void ui_layout_0_loop(void) {
  // Update all text labels
  if (g_state.lbl_name) {
    lv_label_set_text(g_state.lbl_name, g_state.data_name);
  }
  if (g_state.lbl_index) {
    lv_label_set_text(g_state.lbl_index, g_state.data_index);
  }
  if (g_state.lbl_temp) {
    lv_label_set_text(g_state.lbl_temp, g_state.data_temp);
  }
  if (g_state.lbl_measurement) {
    lv_label_set_text(g_state.lbl_measurement, g_state.data_measurement);
  }
  if (g_state.lbl_battery) {
    lv_label_set_text(g_state.lbl_battery,
                      strcmp(g_state.data_battery_voltage, "--")
                          ? g_state.data_battery_voltage
                          : g_state.data_battery_percentage);
  }
  if (g_state.lbl_time) {
    lv_label_set_text(g_state.lbl_time, g_state.data_time);
  }
  if (g_state.lbl_status) {
    lv_label_set_text(g_state.lbl_status, g_state.data_status);
  }

  // Update history items
  for (int i = 0; i < 5; i++) {
    if (g_state.lbl_history[i]) {
      lv_label_set_text(g_state.lbl_history[i], g_state.data_history[i]);
    }
  }
}

/**
 * Layout 1 loop handler
 */
void ui_layout_1_loop(void) {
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
      lv_scr_act(), 260, 5, g_state.battery_percentage);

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

#endif  // ENABLE_LVGL && UI_LAYOUT_320X240

// EOF
