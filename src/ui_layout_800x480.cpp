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
#if defined(ENABLE_LVGL) && defined(UI_LAYOUT_800X480)

// Layouts 2 and 3 for 800x480 panels.

#include <string.h>

#include <ui_layout_internal.hpp>

// ── 800×480 layouts ──────────────────────────────────────────────────────────

/**
 * Setup layout 2 (compact, 800×480): left panel with key values, right panel
 * with history. Mirrors layout 0 philosophy on a larger canvas.
 */
void ui_layout_2_setup(void) {
  lv_obj_t* scr = lv_scr_act();
  if (!scr) return;

  ui_theme_colors_t tc = ui_get_theme_colors(
      g_state.flg_darkmode ? UI_THEME_DARK : UI_THEME_LIGHT);

  // ── Header (full width, h=54) ──────────────────────────────────────────────
  g_state.lbl_name = create_label(scr, "", 5, 5, 600, 44,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_20);
  lv_obj_set_style_bg_color(g_state.lbl_name, tc.panel_alt_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_name, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_name, 8, 0);
  lv_obj_set_style_pad_top(g_state.lbl_name, 8, LV_PART_MAIN);

  g_state.lbl_index = create_label(scr, "", 615, 5, 80, 44,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_16);
  lv_obj_set_style_bg_color(g_state.lbl_index, tc.muted_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_index, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_index, 6, 0);
  lv_obj_set_style_pad_top(g_state.lbl_index, 10, LV_PART_MAIN);

  g_state.lbl_battery = create_label(scr, "", 705, 5, 90, 44,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_16);
  lv_obj_set_style_bg_color(g_state.lbl_battery, tc.panel_alt_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_battery, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_battery, 6, 0);
  lv_obj_set_style_pad_top(g_state.lbl_battery, 10, LV_PART_MAIN);

  // ── Left panel: measurement, temp, time (x=5..524) ────────────────────────
  g_state.lbl_measurement = create_label(scr, "", 5, 64, 520, 80,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_28);
  lv_obj_set_style_bg_color(g_state.lbl_measurement, tc.panel_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_measurement, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_measurement, 12, 0);
  lv_obj_set_style_pad_top(g_state.lbl_measurement, 18, LV_PART_MAIN);

  g_state.lbl_temp = create_label(scr, "", 5, 152, 255, 48,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_20);
  lv_obj_set_style_bg_color(g_state.lbl_temp, tc.panel_alt_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_temp, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_temp, 10, 0);
  lv_obj_set_style_pad_top(g_state.lbl_temp, 10, LV_PART_MAIN);

  g_state.lbl_time = create_label(scr, "", 5, 208, 520, 36,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_14);
  lv_obj_set_style_bg_color(g_state.lbl_time, tc.muted_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_time, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_time, 6, 0);
  lv_obj_set_style_pad_top(g_state.lbl_time, 8, LV_PART_MAIN);

  // ── Right panel: history list (x=540..795) ────────────────────────────────
  for (int i = 0; i < 5; i++) {
    g_state.lbl_history[i] = create_label(scr, "", 540, 64 + (i * 72), 255, 66,
        LV_TEXT_ALIGN_LEFT, tc.text, &lv_font_montserrat_14);
    lv_obj_set_style_pad_left(g_state.lbl_history[i], 6, LV_PART_MAIN);
    lv_obj_set_style_pad_top(g_state.lbl_history[i], 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(g_state.lbl_history[i], tc.muted_bg, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(g_state.lbl_history[i], LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_radius(g_state.lbl_history[i], 6, 0);
  }

  // ── Status bar (full width, pinned to bottom) ─────────────────────────────
  g_state.lbl_status = create_label(scr, "", 0, 432, 800, 48,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_14);
  lv_obj_set_style_bg_color(g_state.lbl_status, tc.status_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_status, LV_OPA_60, LV_PART_MAIN);
  lv_obj_set_style_pad_top(g_state.lbl_status, 12, LV_PART_MAIN);
}

/**
 * Setup layout 3 (detail, 800×480): larger text, full metadata row, battery
 * canvas. Mirrors layout 1 philosophy on a larger canvas.
 */
void ui_layout_3_setup(void) {
  lv_obj_t* scr = lv_scr_act();
  if (!scr) return;

  ui_theme_colors_t tc = ui_get_theme_colors(
      g_state.flg_darkmode ? UI_THEME_DARK : UI_THEME_LIGHT);

  // ── Header (full width, h=54) ──────────────────────────────────────────────
  g_state.lbl_name = create_label(scr, "", 5, 5, 570, 44,
      LV_TEXT_ALIGN_LEFT, tc.text, &lv_font_montserrat_20);
  lv_obj_set_style_bg_color(g_state.lbl_name, tc.panel_alt_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_name, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_name, 8, 0);
  lv_obj_set_style_pad_top(g_state.lbl_name, 10, LV_PART_MAIN);
  lv_obj_set_style_pad_left(g_state.lbl_name, 8, LV_PART_MAIN);

  g_state.wid_battery_canvas =
      create_battery_indicator(scr, 588, 7, g_state.battery_percentage);

  g_state.lbl_index = create_label(scr, "", 680, 5, 115, 44,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_16);
  lv_obj_set_style_bg_color(g_state.lbl_index, tc.muted_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_index, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_index, 6, 0);
  lv_obj_set_style_pad_top(g_state.lbl_index, 10, LV_PART_MAIN);

  // ── Left panel: big values + metadata (x=5..524) ──────────────────────────
  g_state.lbl_measurement = create_label(scr, "", 5, 64, 520, 96,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_28);
  lv_obj_set_style_bg_color(g_state.lbl_measurement, tc.panel_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_measurement, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_measurement, 12, 0);
  lv_obj_set_style_pad_top(g_state.lbl_measurement, 28, LV_PART_MAIN);

  g_state.lbl_temp = create_label(scr, "", 5, 168, 520, 56,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_28);
  lv_obj_set_style_bg_color(g_state.lbl_temp, tc.panel_alt_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_temp, LV_OPA_80, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_temp, 10, 0);
  lv_obj_set_style_pad_top(g_state.lbl_temp, 12, LV_PART_MAIN);

  // Metadata row 1: time ago (left) + RSSI (right)
  g_state.lbl_time = create_label(scr, "", 5, 234, 255, 36,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_16);
  lv_obj_set_style_bg_color(g_state.lbl_time, tc.muted_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_time, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_time, 8, 0);
  lv_obj_set_style_pad_top(g_state.lbl_time, 7, LV_PART_MAIN);

  g_state.lbl_rssi = create_label(scr, "", 268, 234, 257, 36,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_16);
  lv_obj_set_style_bg_color(g_state.lbl_rssi, tc.muted_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_rssi, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_rssi, 8, 0);
  lv_obj_set_style_pad_top(g_state.lbl_rssi, 7, LV_PART_MAIN);

  // Metadata row 2: type (left) + source (right)
  g_state.lbl_type = create_label(scr, "", 5, 278, 255, 32,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_14);
  lv_obj_set_style_bg_color(g_state.lbl_type, tc.muted_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_type, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_type, 6, 0);
  lv_obj_set_style_pad_top(g_state.lbl_type, 6, LV_PART_MAIN);

  g_state.lbl_source = create_label(scr, "", 268, 278, 257, 32,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_14);
  lv_obj_set_style_bg_color(g_state.lbl_source, tc.muted_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_source, LV_OPA_70, LV_PART_MAIN);
  lv_obj_set_style_radius(g_state.lbl_source, 6, 0);
  lv_obj_set_style_pad_top(g_state.lbl_source, 6, LV_PART_MAIN);

  // ── Right panel: history list (x=540..795) ────────────────────────────────
  for (int i = 0; i < 5; i++) {
    g_state.lbl_history[i] = create_label(scr, "", 540, 64 + (i * 72), 255, 66,
        LV_TEXT_ALIGN_LEFT, tc.text, &lv_font_montserrat_16);
    lv_obj_set_style_pad_left(g_state.lbl_history[i], 6, LV_PART_MAIN);
    lv_obj_set_style_pad_top(g_state.lbl_history[i], 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(g_state.lbl_history[i], tc.muted_bg, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(g_state.lbl_history[i], LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_radius(g_state.lbl_history[i], 6, 0);
  }

  // ── Status bar (full width, pinned to bottom) ─────────────────────────────
  g_state.lbl_status = create_label(scr, "", 0, 432, 800, 48,
      LV_TEXT_ALIGN_CENTER, tc.text, &lv_font_montserrat_14);
  lv_obj_set_style_bg_color(g_state.lbl_status, tc.status_bg, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(g_state.lbl_status, LV_OPA_60, LV_PART_MAIN);
  lv_obj_set_style_pad_top(g_state.lbl_status, 12, LV_PART_MAIN);
}

// ── 800×480 loop handlers ─────────────────────────────────────────────────────

void ui_layout_2_loop(void) {
  if (g_state.lbl_name) lv_label_set_text(g_state.lbl_name, g_state.data_name);
  if (g_state.lbl_index) lv_label_set_text(g_state.lbl_index, g_state.data_index);
  if (g_state.lbl_battery)
    lv_label_set_text(g_state.lbl_battery,
        strcmp(g_state.data_battery_voltage, "--")
            ? g_state.data_battery_voltage
            : g_state.data_battery_percentage);
  if (g_state.lbl_measurement)
    lv_label_set_text(g_state.lbl_measurement, g_state.data_measurement);
  if (g_state.lbl_temp) lv_label_set_text(g_state.lbl_temp, g_state.data_temp);
  if (g_state.lbl_time) lv_label_set_text(g_state.lbl_time, g_state.data_time);
  if (g_state.lbl_status)
    lv_label_set_text(g_state.lbl_status, g_state.data_status);
  for (int i = 0; i < 5; i++) {
    if (g_state.lbl_history[i])
      lv_label_set_text(g_state.lbl_history[i], g_state.data_history[i]);
  }
}

void ui_layout_3_loop(void) {
  if (g_state.lbl_name) lv_label_set_text(g_state.lbl_name, g_state.data_name);
  if (g_state.lbl_index) lv_label_set_text(g_state.lbl_index, g_state.data_index);

  // Recreate battery canvas each loop (percentage may have changed)
  if (g_state.wid_battery_canvas) lv_obj_del(g_state.wid_battery_canvas);
  g_state.wid_battery_canvas =
      create_battery_indicator(lv_scr_act(), 588, 7, g_state.battery_percentage);

  if (g_state.lbl_measurement)
    lv_label_set_text(g_state.lbl_measurement, g_state.data_measurement);
  if (g_state.lbl_temp) lv_label_set_text(g_state.lbl_temp, g_state.data_temp);
  if (g_state.lbl_time) lv_label_set_text(g_state.lbl_time, g_state.data_time_ago);
  if (g_state.lbl_rssi) lv_label_set_text(g_state.lbl_rssi, g_state.data_rssi);
  if (g_state.lbl_type) lv_label_set_text(g_state.lbl_type, g_state.data_type);
  if (g_state.lbl_source)
    lv_label_set_text(g_state.lbl_source, g_state.data_source);
  if (g_state.lbl_status)
    lv_label_set_text(g_state.lbl_status, g_state.data_status);
  for (int i = 0; i < 5; i++) {
    if (g_state.lbl_history[i])
      lv_label_set_text(g_state.lbl_history[i], g_state.data_history[i]);
  }
}

#endif  // ENABLE_LVGL && UI_LAYOUT_800X480

// EOF
