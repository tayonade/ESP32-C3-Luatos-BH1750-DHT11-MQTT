#ifndef MQTT_HANDLER_H
#define MQTT_HANDLER_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"

class MQTTHandler
{
private:
    WiFiClient espClient;
    PubSubClient client;
    unsigned long lastPublish;

public:
    MQTTHandler();

    void init();
    void connect();
    void checkConnection();
    bool publishData(float temperature, float humidity, float lightLevel);
    bool shouldPublish();
    void updateLastPublish();

private:
    String createPayload(float temperature, float humidity, float lightLevel);
};

#endif