/*
 * GravityMon Gateway UI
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

import { ref } from 'vue'
import i18n from '@/modules/i18n'

export const httpHeaderOptions = ref([
  { label: 'JSON data', value: 'Content-Type: application/json' },
  { label: 'Form data', value: 'Content-Type: x-www-form-urlencoded' },
  { label: 'Authorization', value: 'Authorization: Basic {enter token here}' },
  { label: 'No Cache', value: 'Pragma: no-cache' },
  { label: 'User agent', value: 'User-Agent: gravitymon-gateway' }
])

export const httpPostUrlOptions = ref([
  {
    label: 'BrewGraph gravity',
    value: 'http://ingest.brewgraph.com/ingest/gravitymon'
  },
  {
    label: 'BrewGraph pressure',
    value: 'http://ingest.brewgraph.com/ingest/pressuremon'
  },
  {
    label: 'BrewGraph auto',
    value: 'http://ingest.brewgraph.com/ingest/dispatch'
  },
  { label: 'Brewfather ispindel', value: 'http://log.brewfather.net/ispindel?id=<yourid>' },
  { label: 'Brewfather stream', value: 'http://log.brewfather.net/stream?id=<yourid>' },
  {
    label: 'UBI dots',
    value: 'http://industrial.api.ubidots.com/api/v1.6/devices/<devicename>/?token=<api-token>'
  },
  {
    label: 'UBI dots secure',
    value: 'https://industrial.api.ubidots.com/api/v1.6/devices/<devicename>/?token=<api-token>'
  },
  { label: 'Brewersfriend (P)', value: 'http://log.brewersfriend.com/ispindel/[API KEY]' },
  { label: 'Brewersfriend (SG)', value: 'http://log.brewersfriend.com/ispindel_sg/[API KEY]' },
  { label: 'Brewspy', value: 'http://brew-spy.com/api/ispindel' },
  { label: 'Thingsspeak', value: 'http://api.thingspeak.com/update.json' },
  { label: 'Blynk', value: 'http://blynk.cloud/external/api/batch/update' },
  { label: 'Bierdot bricks', value: 'https://brewbricks.com/api/iot/v1' }
])

export const httpGetUrlOptions = ref([{ label: '-blank-', value: '' }])

// Describes how often a push target sends data, given the device sleep interval
// and the target's skip interval (number of sleep cycles to skip between pushes).
// Same as in gravitymon.
export function skipIntervalHint(sleepInterval, skip) {
  const total = Number(sleepInterval) * (Number(skip) + 1)
  if (!Number.isFinite(total) || total <= 0) return ''

  const h = Math.floor(total / 3600)
  const m = Math.floor((total % 3600) / 60)
  const s = total % 60
  const period = [h && `${h} h`, m && `${m} min`, s && `${s} s`].filter(Boolean).join(' ')
  return i18n.global.t('push_common.skip_interval_hint', { period })
}

// Translates a firmware ESPFWK_WEB_ERR message code, falling back to the
// device's raw (English) message text for codes not yet in locales/*.json.
export function resolveMessage(code, fallbackText) {
  const { t, te } = i18n.global
  return code && te(`messages.${code}`) ? t(`messages.${code}`) : fallbackText
}

// Warn when a BrewGraph type specific endpoint also receives the other measurement type
export const brewgraphEndpointWarning = (url, gravityEnabled, pressureEnabled) => {
  if (typeof url !== 'string') return ''

  if (url.includes('brewgraph.com/ingest/gravitymon') && pressureEnabled)
    return 'The BrewGraph gravity endpoint only accepts gravity data. Disable "Enable pressure" for this target, or use the BrewGraph pressure or auto endpoint.'

  if (url.includes('brewgraph.com/ingest/pressuremon') && gravityEnabled)
    return 'The BrewGraph pressure endpoint only accepts pressure data. Disable "Enable gravity" for this target, or use the BrewGraph gravity or auto endpoint.'

  return ''
}
