#include "WiFiHandler.h"

void WiFiHandler::connect()
{
    WiFiManager wm;

    Serial.println(F("Connecting to WiFi..."));

    if (!wm.autoConnect(WiFiConfig::AP_NAME, WiFiConfig::AP_PASSWORD))
    {
        Serial.println(F("WiFi connection failed. Restarting..."));
        ESP.restart();
    }

    Serial.println(F("Connected to WiFi!"));
    Serial.print(F("IP Address: "));
    Serial.println(WiFi.localIP());
    Serial.println();
}