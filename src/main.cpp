#include <Arduino.h>
#include "config.h"
#include "WiFiHandler.h"
#include "Sensors.h"
#include "MQTTHandler.h"

// Create instances
SensorManager sensors;
MQTTHandler mqtt;

void setup()
{
  Serial.begin(9600);
  Serial.println(F("\n\n=== ESP32 Environment Monitor ===\n"));

  // Initialize components
  sensors.init();
  WiFiHandler::connect();
  mqtt.init();
  mqtt.connect();

  Serial.println(F("=== Setup Complete! ===\n"));
}

void loop()
{
  // Maintain MQTT connection
  mqtt.checkConnection();

  // Read all sensors
  sensors.readAll();

  // Publish data periodically
  if (mqtt.shouldPublish())
  {
    mqtt.publishData(
        sensors.getTemperature(),
        sensors.getHumidity(),
        sensors.getLightLevel());
    mqtt.updateLastPublish();
  }

  delay(Timing::LOOP_DELAY);
}