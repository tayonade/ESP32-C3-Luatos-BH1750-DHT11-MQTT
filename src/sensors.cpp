#include "Sensors.h"

SensorManager::SensorManager()
    : dht(DHTPIN, DHTTYPE),
      lightMeter(0x23),
      temperature(0.0),
      humidity(0.0),
      lightLevel(0.0) {}

void SensorManager::init()
{
    initDHT();
    initBH1750();
}

void SensorManager::initDHT()
{
    dht.begin();
    Serial.println(F("\n=== DHT11 Sensor Initialized ==="));
    printSensorInfo();
}

void SensorManager::initBH1750()
{
    Wire.begin(8, 9); // ESP32-C3: SDA=GPIO8, SCL=GPIO9

    if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE))
    {
        Serial.println(F("=== BH1750 Sensor Initialized ===\n"));
    }
    else
    {
        Serial.println(F("ERROR: BH1750 initialization failed!\n"));
    }
}

void SensorManager::printSensorInfo()
{
    sensor_t sensor;

    // Temperature sensor info
    dht.temperature().getSensor(&sensor);
    Serial.println(F("Temperature Sensor:"));
    Serial.printf("  Type: %s\n", sensor.name);
    Serial.printf("  Range: %.1f°C to %.1f°C\n", sensor.min_value, sensor.max_value);
    Serial.printf("  Resolution: %.2f°C\n", sensor.resolution);

    // Humidity sensor info
    dht.humidity().getSensor(&sensor);
    Serial.println(F("\nHumidity Sensor:"));
    Serial.printf("  Type: %s\n", sensor.name);
    Serial.printf("  Range: %.1f%% to %.1f%%\n", sensor.min_value, sensor.max_value);
    Serial.printf("  Resolution: %.2f%%\n\n", sensor.resolution);
}

void SensorManager::readDHT()
{
    sensors_event_t event;

    dht.temperature().getEvent(&event);
    if (!isnan(event.temperature))
    {
        temperature = event.temperature;
        Serial.printf("Temperature: %.2f°C\n", temperature);
    }
    else
    {
        Serial.println(F("ERROR: Failed to read temperature!"));
    }

    dht.humidity().getEvent(&event);
    if (!isnan(event.relative_humidity))
    {
        humidity = event.relative_humidity;
        Serial.printf("Humidity: %.2f%%\n", humidity);
    }
    else
    {
        Serial.println(F("ERROR: Failed to read humidity!"));
    }
}

void SensorManager::readBH1750()
{
    if (lightMeter.measurementReady())
    {
        lightLevel = lightMeter.readLightLevel();
        Serial.printf("Light Level: %.2f lx\n", lightLevel);
    }
}

void SensorManager::readAll()
{
    readDHT();
    readBH1750();
    Serial.println();
}