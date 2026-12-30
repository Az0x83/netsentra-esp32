#include <Arduino.h>
#include <Netsentra.h>
#include "secrets.h"

Netsentra device("esp32-01", SERVER_URL, API_KEY, 25);

void setup()
{
    Serial.begin(115200);
    device.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop()
{
    device.update();
}