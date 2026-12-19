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
#ifndef SRC_GATEWAY_BUTTONS_HPP_
#define SRC_GATEWAY_BUTTONS_HPP_

#include <stdint.h>

// Boards without a touch screen page through the measurements with physical
// buttons instead. Enable with -D ENABLE_BUTTONS=1 and set the active-low pins
// with -D BUTTON_NEXT_PIN=<gpio> -D BUTTON_PREV_PIN=<gpio>.
namespace gateway_buttons {

// Debounces one active-low button sampled from a polling loop. update()
// returns true exactly once per press, after the level has been stable for
// settle_ms. A button already held at start-up is reported once as well.
class Debouncer {
 public:
  explicit Debouncer(uint32_t settle_ms = 30) : settle_ms_(settle_ms) {}

  bool update(bool pressed, uint32_t now_ms) {
    if (pressed != raw_) {
      raw_ = pressed;
      changed_ms_ = now_ms;
    }
    if (raw_ != stable_ &&
        static_cast<uint32_t>(now_ms - changed_ms_) >= settle_ms_) {
      stable_ = raw_;
      return stable_;
    }
    return false;
  }

 private:
  uint32_t settle_ms_;
  uint32_t changed_ms_ = 0;
  bool raw_ = false;
  bool stable_ = false;
};

}  // namespace gateway_buttons

#endif  // SRC_GATEWAY_BUTTONS_HPP_
