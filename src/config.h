#ifndef CONFIG_H
#define CONFIG_H

#define DHTPIN 2
#define DHTTYPE DHT11

namespace MQTTConfig
{
    constexpr const char *BROKER = "broker.emqx.io";
    constexpr const char *TOPIC = "2702272836/environment";
    constexpr const char *USERNAME = "emqx";
    constexpr const char *PASSWORD = "public";
    constexpr int PORT = 1883;
}

namespace WiFiConfig
{
    constexpr const char *AP_NAME = "SKIBIDISIGMA67";
    constexpr const char *AP_PASSWORD = "password";
}

namespace Timing
{
    constexpr unsigned long PUBLISH_INTERVAL = 5000;
    constexpr unsigned long LOOP_DELAY = 1000;
}

#endif