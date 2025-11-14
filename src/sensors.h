#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include <BH1750.h>
#include <Wire.h>
#include "config.h"

class SensorManager
{
private:
    DHT_Unified dht;
    BH1750 lightMeter;

    float temperature;
    float humidity;
    float lightLevel;

public:
    SensorManager();

    void init();
    void readAll();

    // Getters
    float getTemperature() const { return temperature; }
    float getHumidity() const { return humidity; }
    float getLightLevel() const { return lightLevel; }

private:
    void initDHT();
    void initBH1750();
    void readDHT();
    void readBH1750();
    void printSensorInfo();
};

#endif