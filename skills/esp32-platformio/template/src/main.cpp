#include <Arduino.h>
#include <esp_system.h>

#ifndef ENABLE_STATUS_LED
#define ENABLE_STATUS_LED 0
#endif

namespace {
constexpr unsigned long kMonitorBaud = 115200;
constexpr unsigned long kStatusIntervalMs = 1000;
constexpr const char* kGreen = "\033[32m";
constexpr const char* kCyan = "\033[36m";
constexpr const char* kReset = "\033[0m";
unsigned long lastStatusMs = 0;
#if ENABLE_STATUS_LED && defined(LED_BUILTIN)
bool ledOn = false;
#endif
}  // namespace

void setup() {
    Serial.begin(kMonitorBaud);
#if ENABLE_STATUS_LED && defined(LED_BUILTIN)
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, LOW);
#endif
    const String chipModel = ESP.getChipModel();
    Serial.printf("%s[INFO] ESP32 PlatformIO / Arduino | board=esp32doit-devkit-v1%s\n",
                  kGreen, kReset);
    Serial.printf("[INFO] Chip: %s rev %u | CPU: %lu MHz | Flash: %lu bytes\n",
                  chipModel.c_str(), static_cast<unsigned>(ESP.getChipRevision()),
                  static_cast<unsigned long>(ESP.getCpuFreqMHz()),
                  static_cast<unsigned long>(ESP.getFlashChipSize()));
    Serial.printf("[INFO] Reset reason: %d | Free heap: %lu bytes\n",
                  static_cast<int>(esp_reset_reason()),
                  static_cast<unsigned long>(ESP.getFreeHeap()));
}

void loop() {
    const unsigned long now = millis();
    // Unsigned subtraction remains valid across millis() rollover.
    if (now - lastStatusMs >= kStatusIntervalMs) {
        lastStatusMs = now;
#if ENABLE_STATUS_LED && defined(LED_BUILTIN)
        ledOn = !ledOn;
        digitalWrite(LED_BUILTIN, ledOn ? HIGH : LOW);
#endif
        Serial.printf("%s[INFO] Uptime: %lu ms | Free heap: %lu bytes%s\n",
                      kCyan, now, static_cast<unsigned long>(ESP.getFreeHeap()),
                      kReset);
    }
    delay(1);  // Yield to background tasks without blocking for a status interval.
}
