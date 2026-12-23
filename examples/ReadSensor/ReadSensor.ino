// Prints temperature and humidity. / Sicaklik ve nemi yazar.
#include <DhtEdge.h>

const uint8_t DHT_PIN = 4;                  // change to your pin / kendi pinini yaz
DhtEdge dht(DHT_PIN, DhtModel::DHT22);      // blue module / mavi modul: DhtModel::DHT11

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  if (dht.ready()) {
    DhtReading r;
    const DhtStatus status = dht.read(r);
    if (status == DhtStatus::Ok) Serial.printf("%.1f C  %.1f %%\n", r.temperature, r.humidity);
    else Serial.printf("DHT: %s\n", dhtStatusText(status));
  }
  delay(10);                                // your other work goes here
}
