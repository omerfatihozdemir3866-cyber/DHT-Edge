# DhtEdge

[![Checks](https://github.com/omerfatihozdemir3866-cyber/DHT-Edge/actions/workflows/build.yml/badge.svg)](https://github.com/omerfatihozdemir3866-cyber/DHT-Edge/actions) · [English](README.md) · [DHT22 datasheet](https://www.sparkfun.com/datasheets/Sensors/Temperature/DHT22.pdf) · [MIT](LICENSE)

ESP32'de DHT22 (AM2302) ve DHT11 sensörlerini kesmeleri kapatmadan okur. Okuma başarısızsa nedenini söyler. Başka kütüphane gerekmez.

> **Deneme aşamasında.** Çözücü benzetilmiş sinyallerle test edildi; örnek ESP32, ESP32-S3 ve Deneyap Kart v2 için derlendi. Deneyap Kart v2 ile gerçek DHT22'de kısa bir denemede çalıştı. DHT11 ve öteki kartlar henüz denenmedi; geri bildirim işe yarar.

## Hızlı başlangıç

```cpp
#include <DhtEdge.h>

DhtEdge dht(4, DhtModel::DHT22);      // pin, model (ya da DhtModel::DHT11)

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  if (dht.ready()) {
    DhtReading r;
    DhtStatus durum = dht.read(r);
    if (durum == DhtStatus::Ok) Serial.printf("%.1f C  %.1f %%\n", r.temperature, r.humidity);
    else Serial.println(dhtStatusText(durum));
  }
  delay(10);
}
```

Örneğin tamamı: [ReadSensor](examples/ReadSensor/ReadSensor.ino). Arduino-ESP32 3.x gerekir.

## Durum değerleri

| Durum | Anlamı |
|---|---|
| `Ok` | Yeni değerler yazıldı |
| `TooSoon` | Sensöre ara vermek gerekiyor: DHT22 için 2 sn, DHT11 için ve `begin()` sonrasında 1 sn |
| `NoResponse` | Sinyal yok. Kabloyu, beslemeyi ve pini denetle |
| `BadTiming` | Sinyal eksik ya da bozuk. Sonraki okumayı dene |
| `BadChecksum` | Veri yolda bozuldu |
| `OutOfRange` | Sağlama tutuyor ama değer olanaksız |

`Ok` dışındaki durumlarda önceki değerlerin değişmez.

## Nasıl çalışır

Sensör 40 bit yollar. İki düşüş arası 0 için yaklaşık 77 µs, 1 için 120 µs'dir. Kesme her düşüşün zamanını saklar, bitler sonra çözülür. Bir okuma yaklaşık 9 ms sürer (DHT11: 28 ms); çoğu `delay()` içinde geçer, öteki görevler çalışmayı sürdürür.

## Notlar

- **Besleme:** ESP32'de 3,3 V kullan; veri hattı da 3,3 V'ta kalır.
- **Direnç:** modüllerin çoğunda vardır. Çıplak sensörde veri ile 3,3 V arasına 4,7–10 kΩ koy.
- **Eksi sıcaklık:** hem kılavuzdaki işaret biti hem de bazı klonların kullandığı ikiye tümleyen biçimi anlaşılır.
- `read()`'i tek görevden çağır. Kesmeleri yaklaşık 20 µs'den uzun durduran işler (ör. flash'a yazma) `BadTiming`'e yol açabilir.

## Testler

```sh
g++ -std=c++11 -Wall -Wextra -Isrc tests/test.cpp -o /tmp/test && /tmp/test
```
