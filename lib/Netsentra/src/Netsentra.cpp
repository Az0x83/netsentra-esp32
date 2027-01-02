#include "Netsentra.h"
#include <WiFi.h>
#include <HTTPClient.h>

// Store the settings (ledPin = -1 means no LED)
Netsentra::Netsentra(const char *deviceId, const char *serverUrl, const char *apiKey, int ledPin)
    : _deviceId(deviceId), _serverUrl(serverUrl), _apiKey(apiKey), _ledPin(ledPin) {}

// Connect to Wifi (blocks until connected)
void Netsentra::begin(const char *ssid, const char *password)
{
    // only if there is a LED
    if (_ledPin >= 0)
        pinMode(_ledPin, OUTPUT);

    WiFi.mode(WIFI_STA); // station mode
    WiFi.begin(ssid, password);

    Serial.print("Connecting");
    while (WiFi.status() != WL_CONNECTED)
    {
        // toggle the LED if it exists
        if (_ledPin >= 0)
            digitalWrite(_ledPin, !digitalRead(_ledPin));

        delay(500);
        Serial.print(".");
    }

    // LED stays on once connected to the wifi
    if (_ledPin >= 0)
        digitalWrite(_ledPin, HIGH);

    Serial.println();
    Serial.print("Connected, IP address: ");
    Serial.println(WiFi.localIP());
}

void Netsentra::update()
{
    sendHeartbeat();
    delay(10000); // every 10 s
}

// Send one authenticated heartbeat to the server
void Netsentra::sendHeartbeat()
{
    if (WiFi.status() != WL_CONNECTED)
        return;

    HTTPClient http;
    http.begin(_serverUrl);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("X-API-Key", _apiKey);

    // JSON body device name and seconds since boot
    String body = "{\"device_id\":\"" + String(_deviceId) +
                  "\",\"uptime\":" + String(millis() / 1000) + "}";

    int code = http.POST(body);
    Serial.println(code);

    // short blink when the server accepts
    if (code == 200 && _ledPin >= 0)
    {
        digitalWrite(_ledPin, LOW);
        delay(150);
        digitalWrite(_ledPin, HIGH);
    }

    http.end();
}