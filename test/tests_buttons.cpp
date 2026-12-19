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
#include <AUnit.h>

#include <gateway_buttons.hpp>

test(button_debounce_reports_press_once) {
  gateway_buttons::Debouncer b(30);

  assertFalse(b.update(false, 0));
  assertFalse(b.update(true, 100));    // press starts, not settled yet
  assertFalse(b.update(true, 120));    // 20 ms
  assertTrue(b.update(true, 130));     // 30 ms: reported
  assertFalse(b.update(true, 500));    // still held: not reported again
  assertFalse(b.update(false, 600));   // release starts
  assertFalse(b.update(false, 700));   // release settles, no event
  assertFalse(b.update(true, 800));    // second press starts
  assertTrue(b.update(true, 830));     // second press reported
}

test(button_debounce_ignores_bounce) {
  gateway_buttons::Debouncer b(30);

  assertFalse(b.update(true, 100));
  assertFalse(b.update(false, 110));   // bounce, restarts the timer
  assertFalse(b.update(true, 115));
  assertFalse(b.update(true, 140));    // only 25 ms since last change
  assertTrue(b.update(true, 145));
}

test(button_debounce_wraps_millis) {
  gateway_buttons::Debouncer b(30);

  assertFalse(b.update(true, 0xFFFFFFF0u));
  assertTrue(b.update(true, 0x00000010u));  // 32 ms later across wraparound
}
