#include "DhtEdge.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
static int failures = 0;
#define CHECK(c) do { if (!(c)) { printf("FAILED line %d: %s\n", __LINE__, #c); failures++; } } while (0)
typedef std::vector<uint32_t> Edges;
typedef uint8_t Bytes[5];
static bool near(float a, float b) { return std::fabs(a - b) < 0.05f; }

static Edges line(const Bytes &b, bool response, uint32_t t = 1000, int late = 0) {
  Edges e;
  if (response) e.push_back(t);
  t += 160; e.push_back(t);
  for (int i = 0; i < 40; i++) { t += ((b[i / 8] >> (7 - i % 8)) & 1) ? 120 : 77; e.push_back(t + (i % 2 ? late : 0)); }
  return e;
}
static DhtStatus edges(const Edges &e, Bytes &out) { memset(out, 0, 5); return dhtedge::decodeEdges(e.data(), (uint8_t)e.size(), out); }
static DhtStatus value(uint8_t a, uint8_t b, uint8_t c, uint8_t d, DhtModel m, DhtReading &r) {
  const Bytes x = {a, b, c, d, (uint8_t)(a + b + c + d)};
  return dhtedge::decodeBytes(x, m, r);
}

int main() {
  const Bytes v = {0x02, 0x8C, 0x01, 0x5F, 0xEE};               // datasheet example: 65.2 %, 35.1 C
  Bytes o;
  for (int response = 0; response < 2; response++) for (int late = -10; late <= 10; late += 10)
    CHECK(edges(line(v, response, 1000, late), o) == DhtStatus::Ok && !memcmp(o, v, 5));
  CHECK(edges(line(v, true, 0xFFFFFFFFu - 2000), o) == DhtStatus::Ok && !memcmp(o, v, 5));   // micros() wraps
  Edges e = line(v, true);
  e.insert(e.begin(), 990);                                      // glitch before the answer
  CHECK(edges(e, o) == DhtStatus::Ok && !memcmp(o, v, 5));
  for (size_t i = 1; i < 42; i++) { e = line(v, true); e.erase(e.begin() + i); CHECK(edges(e, o) == DhtStatus::BadTiming); }
  CHECK(edges(Edges(), o) == DhtStatus::NoResponse);
  CHECK(edges(Edges(48, 5), o) == DhtStatus::BadTiming);

  DhtReading r;
  CHECK(std::isnan(r.temperature) && std::isnan(r.humidity));
  CHECK(value(0x02, 0x8C, 0x01, 0x5F, DhtModel::DHT22, r) == DhtStatus::Ok && near(r.temperature, 35.1f) && near(r.humidity, 65.2f));
  CHECK(value(0x02, 0x8C, 0x80, 0x65, DhtModel::DHT22, r) == DhtStatus::Ok && near(r.temperature, -10.1f));
  CHECK(value(0x02, 0x8C, 0xFF, 0x9B, DhtModel::DHT22, r) == DhtStatus::Ok && near(r.temperature, -10.1f));
  CHECK(value(0x02, 0x8C, 0x00, 0x00, DhtModel::DHT22, r) == DhtStatus::Ok && near(r.temperature, 0.0f));
  CHECK(value(45, 0, 24, 3, DhtModel::DHT11, r) == DhtStatus::Ok && near(r.temperature, 24.3f) && near(r.humidity, 45.0f));

  CHECK(value(0, 0, 0, 0, DhtModel::DHT22, r) == DhtStatus::OutOfRange);
  CHECK(value(0xFF, 0xFF, 0x01, 0x00, DhtModel::DHT22, r) == DhtStatus::OutOfRange);
  CHECK(value(0x02, 0x8C, 0x03, 0x84, DhtModel::DHT22, r) == DhtStatus::OutOfRange);         // 90 C
  const Bytes bad = {0x02, 0x8C, 0x01, 0x5F, 0xEF};
  CHECK(dhtedge::decodeBytes(bad, DhtModel::DHT22, r) == DhtStatus::BadChecksum);
  CHECK(near(r.temperature, 24.3f) && near(r.humidity, 45.0f));                              // unchanged on errors
  CHECK(!strcmp(dhtStatusText(DhtStatus::NoResponse), "no response"));

  if (failures) { printf("%d failed\n", failures); return 1; }
  printf("All DHT tests passed\n");
}
