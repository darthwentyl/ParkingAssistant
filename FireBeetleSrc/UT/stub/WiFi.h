#pragma once

#include <cstdlib>

class WiFiClass {
public:
    bool softAP(const char* ssid, const char* passphrase);
};

extern WiFiClass WiFi;