#include <WiFi.h>
#include <WiFiStaticMock.h>

using namespace mocks;

bool WiFiClass::softAP(const char* ssid, const char* passphrase) {
    return WiFiStaticMock::get().softAP(ssid, passphrase);
}

WiFiClass WiFi;