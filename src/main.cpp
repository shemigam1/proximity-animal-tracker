// Proximity Animal Tracker — base station SMOKE TEST
// Scans for BLE advertisements every 5s and prints address + RSSI to serial.
// Purpose: prove the toolchain, flashing, and BLE hardware all work, and that
// RSSI rises toward 0 as a beacon (e.g. a phone) moves closer. This is NOT the
// real firmware — it's the throwaway hello-world before the tracking logic.

#include <Arduino.h>
#include <NimBLEDevice.h>

// Called once for every BLE advertisement the ESP32 hears during a scan.
class ScanCB : public NimBLEAdvertisedDeviceCallbacks {
  void onResult(NimBLEAdvertisedDevice* d) override {
    Serial.printf("Addr %s  RSSI %4d dBm  Name '%s'\n",
                  d->getAddress().toString().c_str(),
                  d->getRSSI(),
                  d->getName().c_str());
  }
};

NimBLEScan* pScan;

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println();
  Serial.println("PAT base station — BLE scan smoke test");

  NimBLEDevice::init("pat-base");
  pScan = NimBLEDevice::getScan();
  pScan->setAdvertisedDeviceCallbacks(new ScanCB(), false);
  pScan->setActiveScan(true);   // also request scan-response (names) from advertisers
  pScan->setInterval(100);
  pScan->setWindow(99);
}

void loop() {
  NimBLEScanResults results = pScan->start(5, false);  // scan for 5 seconds
  Serial.printf("--- scan done: %d devices ---\n", results.getCount());
  pScan->clearResults();
  delay(500);
}
