#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"

const int LED_PIN = 25; // PIN WIFI

void setup()
{
    Serial.begin(115200);
    delay(1000);

    pinMode(LED_PIN, OUTPUT);

    WiFi.mode(WIFI_STA); // Mode station ->  rejoint un réseau existant
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.print("Connecting");
    while (WiFi.status() != WL_CONNECTED) // Attend d'être connecté
    {
        digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // toggle ON/OFF la led
        delay(500);
        Serial.print(".");
    }

    digitalWrite(LED_PIN, HIGH); // connecté -> ON
    Serial.println();
    Serial.print("Connected, IP address: ");
    Serial.println(WiFi.localIP());
}

void loop()
{
}