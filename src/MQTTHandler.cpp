#include "MQTTHandler.h"

MQTTHandler::MQTTHandler()
    : client(espClient),
      lastPublish(0) {}

void MQTTHandler::init()
{
    client.setServer(MQTTConfig::BROKER, MQTTConfig::PORT);
    client.setKeepAlive(60);
    Serial.println(F("MQTT client configured"));
}

void MQTTHandler::connect()
{
    while (!client.connected())
    {
        String clientId = "esp32-client-" + String(WiFi.macAddress());
        Serial.printf("Connecting to MQTT as %s...\n", clientId.c_str());

        if (client.connect(clientId.c_str(),
                           MQTTConfig::USERNAME,
                           MQTTConfig::PASSWORD))
        {
            Serial.println(F("Connected to MQTT broker!\n"));
        }
        else
        {
            Serial.printf("Connection failed (rc=%d). Retrying in 5s...\n",
                          client.state());
            delay(5000);
        }
    }
}

void MQTTHandler::checkConnection()
{
    if (!client.connected())
    {
        connect();
    }
    client.loop();
}

String MQTTHandler::createPayload(float temperature, float humidity, float lightLevel)
{
    StaticJsonDocument<200> doc;
    doc["temperature"] = temperature;
    doc["humidity"] = humidity;
    doc["light"] = lightLevel;
    doc["timestamp"] = millis();

    String payload;
    serializeJson(doc, payload);
    return payload;
}

bool MQTTHandler::publishData(float temperature, float humidity, float lightLevel)
{
    String payload = createPayload(temperature, humidity, lightLevel);

    if (client.publish(MQTTConfig::TOPIC, payload.c_str()))
    {
        Serial.println(F("Data published:"));
        Serial.println(payload);
        Serial.println(F("----------------------------\n"));
        return true;
    }
    else
    {
        Serial.println(F("Failed to publish data!\n"));
        return false;
    }
}

bool MQTTHandler::shouldPublish()
{
    return (millis() - lastPublish >= Timing::PUBLISH_INTERVAL);
}

void MQTTHandler::updateLastPublish()
{
    lastPublish = millis();
}