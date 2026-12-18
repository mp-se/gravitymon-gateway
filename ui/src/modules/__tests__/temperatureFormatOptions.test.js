import { describe, it, expect } from 'vitest'
import {
  temperatureHttpPostFormatOptions,
  temperatureHttpGetFormatOptions,
  temperatureInfluxdb2FormatOptions,
  temperatureMqttFormatOptions
} from '../temperatureFormatOptions'

const lists = {
  post: temperatureHttpPostFormatOptions,
  get: temperatureHttpGetFormatOptions,
  influxdb2: temperatureInfluxdb2FormatOptions,
  mqtt: temperatureMqttFormatOptions
}

describe('temperatureFormatOptions', () => {
  it.each(Object.entries(lists))('%s options have unique labels and url encoded values', (_, list) => {
    expect(list.value.length).toBeGreaterThan(0)
    const labels = list.value.map((o) => o.label)
    expect(new Set(labels).size).toBe(labels.length)

    for (const o of list.value) {
      expect(typeof o.value).toBe('string')
      expect(decodeURIComponent(o.value)).not.toBe('')
      // url encoded: no raw template markers or spaces
      expect(o.value).not.toContain('${')
    }
  })

  it.each(Object.entries(lists))('%s options all use the temperature token', (_, list) => {
    for (const o of list.value) {
      const text = decodeURIComponent(o.value)
      expect(text.includes('${temp}') || text.includes('${temp-null}')).toBe(true)
    }
  })

  it('the first http post option is valid JSON once the tokens are replaced', () => {
    const text = decodeURIComponent(temperatureHttpPostFormatOptions.value[0].value)
    const filled = text.replace(/\$\{[\w-]+\}/g, '1')
    // numbers and quoted strings are both fine with the placeholder "1" inside quotes
    expect(() => JSON.parse(filled.replace(/:\s*1([,}])/g, ':1$1'))).not.toThrow()
  })

  it('mqtt options are separated with a pipe and end with a pipe', () => {
    for (const o of temperatureMqttFormatOptions.value) {
      const text = decodeURIComponent(o.value)
      expect(text.endsWith('|')).toBe(true)
      expect(text.split('|').filter(Boolean).every((l) => l.includes(':'))).toBe(true)
    }
  })

  it('influxdb2 options end with a line feed', () => {
    for (const o of temperatureInfluxdb2FormatOptions.value) {
      expect(decodeURIComponent(o.value).endsWith('\n')).toBe(true)
    }
  })
})
