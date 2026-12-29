#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"
#include <HTTPClient.h>

const int LED_PIN = 25; // PIN LED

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
    if (WiFi.status() == WL_CONNECTED)
    {
        HTTPClient http;
        http.begin(SERVER_URL);
        http.addHeader("Content-Type", "application/json"); // On envoie du JSON
        http.addHeader("X-API-Key", API_KEY);

        String body = "{\"device_id\":\"esp32-01\",\"uptime\":" + String(millis() / 1000) + "}";

        int code = http.POST(body); // Envoie et récupère le code de réponse
        Serial.println(code);

        // La LED scintille quand le serveur accepte le message
        if (code == 200)
        {
            digitalWrite(LED_PIN, LOW);
            delay(150);
            digitalWrite(LED_PIN, HIGH);
        }

        http.end();
    }

    delay(10000); //  heartbeat toutes les 10 secondes
}