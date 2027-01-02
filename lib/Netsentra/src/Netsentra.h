#pragma once
#include <Arduino.h>

class Netsentra
{
public:
    Netsentra(const char *deviceId, const char *serverUrl, const char *apiKey, int ledPin = -1);
    void begin(const char *ssid, const char *password);
    void update();

private:
    void sendHeartbeat();

    const char *_deviceId;
    const char *_serverUrl;
    const char *_apiKey;
    int _ledPin;
};