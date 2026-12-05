#pragma once

#include <Arduino.h>
#include <array>
#include <cstddef>
#include <cstdint>

#include "mqtt.h"

struct TPMSReading {
    bool valid = false;
    char wheel[17] = "";
    char mac[18] = "";
    float batteryVoltage = 0.0F;
    int batteryPercent = 0;
    // DJTPMS frames carry the sensor battery in one byte, but some sensors send
    // 0 there. 0 means "not reported", not "0.0 V / 100 %".
    bool hasBattery = false;
    int temperatureC = 0;
    int absolutePressureKpa = 0;
    int gaugePressureKpa = 0;
    float gaugePressureBar = 0.0F;
    int rssi = 0;
    unsigned long lastSeen = 0;
};

class TPMSManager {
public:
    void begin();
    void loop();
    bool sendDiscovery(MQTT &mqtt, bool allowOffline) const;
    bool sendState(MQTT &mqtt) const;
    void sendAvailability(MQTT &mqtt);
    void resetAvailability();

    static bool parseDjtpmsPayload(const uint8_t *payload,
                                   size_t length,
                                   uint16_t manufacturerId,
                                   bool hasManufacturerId,
                                   TPMSReading &reading);

private:
    std::array<TPMSReading, 4> readings{};
    // Per wheel: -1 nothing published since the MQTT connect, 0 offline, 1 online.
    std::array<int8_t, 4> publishedStatus{-1, -1, -1, -1};
    unsigned long nextSimulationUpdate = 0;
    unsigned long nextBleScan = 0;

    void updateSimulation();
    void scanBle();
    bool applyParsedReading(const char *mac, const TPMSReading &parsed, int rssi);
    TPMSReading *findReadingByMac(const char *mac);
    static int batteryPercentFromVoltage(float voltage);
    static bool parseFrame(uint8_t cid0,
                           uint8_t cid1,
                           const uint8_t *frame12,
                           TPMSReading &reading);
    static uint8_t crc8(const uint8_t *data, size_t length);
};

extern TPMSManager TPMS;
