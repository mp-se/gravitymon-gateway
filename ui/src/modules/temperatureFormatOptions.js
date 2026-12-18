/*
 * Tempmon - Dual License
 *
 * Open Source Use  ->  GNU General Public License v3.0 (GPL v3)
 * Commercial Use   ->  Commercial License Agreement
 *
 * Copyright (c) 2024-2026 Magnus
 *
 * For full license terms and conditions, see LICENSE and LICENSE_COMMERCIAL files.
 * Source: https://github.com/mp-se/tempmon and https://github.com/mp-se/tempmon-ui
 */
import { ref } from 'vue'

// Predefined formats for temperature-only data (TempMon, forwarded chamber / BLE temperature sensors).
// The first entry of each list is the firmware default.

export const temperatureHttpPostFormatOptions = ref([
  {
    label: 'TempMon',
    value: encodeURIComponent(
      '{"name":"${mdns}","id":"${id}","token":"${token}","interval":${sleep-interval},"temperature":${temp},"temperature-unit":"${temp-unit}","battery":${battery},"rssi":${rssi},"run-time":${run-time}}'
    )
  },
  {
    label: 'TempMon (null measurements)',
    value: encodeURIComponent(
      '{"name":"${mdns}","id":"${id}","token":"${token}","interval":${sleep-interval},"temperature":${temp-null},"temperature-unit":"${temp-unit}","battery":${battery},"rssi":${rssi},"run-time":${run-time}}'
    )
  },
  {
    label: 'BrewFatherCustom',
    value: encodeURIComponent(
      '{"name":"${mdns}","temp":${temp},"temp_unit":"${temp-unit}"}'
    )
  }
])

export const temperatureHttpGetFormatOptions = ref([
  {
    label: 'TempMon',
    value: encodeURIComponent(
      '?name=${mdns}&id=${id}&token=${token2}&interval=${sleep-interval}&temperature=${temp}&temperature-unit=${temp-unit}&battery=${battery}&rssi=${rssi}&run-time=${run-time}'
    )
  }
])

export const temperatureInfluxdb2FormatOptions = ref([
  {
    label: 'TempMon',
    value: encodeURIComponent(
      'measurement,host=${mdns},device=${id},temperature-unit=${temp-unit} temp=${temp},battery=${battery},rssi=${rssi}\n'
    )
  }
])

export const temperatureMqttFormatOptions = ref([
  {
    label: 'TempMon',
    value: encodeURIComponent(
      'tempmon/${mdns}/temperature:${temp}|tempmon/${mdns}/temperature-unit:${temp-unit}|tempmon/${mdns}/battery:${battery}|tempmon/${mdns}/interval:${sleep-interval}|tempmon/${mdns}/RSSI:${rssi}|'
    )
  }
])
