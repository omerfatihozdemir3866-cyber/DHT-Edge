# DhtEdge

[![Checks](https://github.com/omerfatihozdemir3866-cyber/DHT-Edge/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/DHT-Edge/actions) · [Türkçe](README.tr.md) · [DHT22 datasheet](https://www.sparkfun.com/datasheets/Sensors/Temperature/DHT22.pdf) · [MIT](LICENSE)

Read DHT22 (AM2302) and DHT11 sensors on ESP32 without disabling interrupts. Each read says what went wrong if it fails. No other library is needed.

> **Experimental.** The decoder is tested with simulated signals and the example compiles for ESP32, ESP32-S3 and Deneyap Kart v2. Confirmed with a physical DHT22 on Deneyap Kart v2 in a short test. DHT11 and other boards have not been tried yet; reports are welcome.

## Quick start

```cpp
#include <DhtEdge.h>

DhtEdge dht(4, DhtModel::DHT22);      // pin, model (or DhtModel::DHT11)

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  if (dht.ready()) {
    DhtReading r;
    DhtStatus status = dht.read(r);
    if (status == DhtStatus::Ok) Serial.printf("%.1f C  %.1f %%\n", r.temperature, r.humidity);
    else Serial.println(dhtStatusText(status));
  }
  delay(10);
}
```

Full example: [ReadSensor](examples/ReadSensor/ReadSensor.ino). Requires Arduino-ESP32 3.x.

## Status values

| Status | Meaning |
|---|---|
| `Ok` | New values were written to the reading |
| `TooSoon` | The sensor needs a pause: 2 s for DHT22, 1 s for DHT11 and after `begin()` |
| `NoResponse` | No signal. Check the wiring, power and pin |
| `BadTiming` | The signal was incomplete or disturbed. Try the next read |
| `BadChecksum` | The data was damaged on the way |
| `OutOfRange` | The checksum matches but the value is impossible |

On any status other than `Ok`, your previous values are left unchanged.

## How it works

The sensor sends 40 bits. The distance between two falling edges is about 77 µs for a 0 and 120 µs for a 1. An interrupt stores the time of each edge and the bits are decoded afterwards. A read takes about 9 ms (DHT11: 28 ms), mostly in `delay()`, so other tasks keep running.

## Notes

- **Power:** use 3.3 V on ESP32 so that the data line stays at 3.3 V.
- **Pull-up:** most modules have one. For a bare sensor add 4.7–10 kΩ between data and 3.3 V.
- **Negative temperatures:** both the sign-bit format in the datasheet and the two's complement format used by some clones are understood.
- Call `read()` from one task only. Code that blocks interrupts for longer than about 20 µs, such as writing to flash, can cause `BadTiming`.

## Tests

```sh
g++ -std=c++11 -Wall -Wextra -Isrc tests/test.cpp -o /tmp/test && /tmp/test
```
