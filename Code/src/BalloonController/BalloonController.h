/*
 * BalloonController.h - Controller library for Launchpad's weather balloon
 * project.
 * Written By Aidan McMillan.
 * Released into the public domain.
 */

#ifndef BalloonController_h

#define BalloonController_h

#include "Arduino.h"

#include "../Logger/Logger.h"

#include "HardwareSerial.h"
#include "time.h"
#include <Adafruit_BMP280.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <TinyGPSPlus.h>
#include <cstdint>

#if defined(RGB_BUILTIN)
#define LED_PIN RGB_BUILTIN
#else
#define LED_PIN 48
#endif

enum class SystemState {
  OK,
  INIT,
  ERR,
};

struct NetworkInfo {
  const char *ssid;
  const char *pw;
};

struct SensorReadings {
  float temperature;
  float humidity;
  float pressure;
  double latitude;
  double longitude;
  float wind_speed;
  float wind_dir;
};

struct LogMessage {
  LogLevel severity;
  const char *task;
  const char *message;
  const char *fmts[];
};

class BalloonController {
public:
  BalloonController();
  SensorReadings readSensors();
  char *formatReadings(SensorReadings readings);
  SystemState getState();
  char *sendData(char *packets[]);

private:
  void _setState(SystemState newState);

  // Initializers
  void _initTimeSync();
  void _initDHT();
  void _initMCP();
  void _initTransmitter();

  // Devices
  DHT dht(DHT22_PIN, DHTTYPE);
  Adafruit_BMP280 bmp;
  Adafruit_MCP4728 mcp;
  TinyGPSPlus gps;

  // Constants
  const NetworkInfo _networks[] = {
      {"IoT", "launchRob0t$!"},
      {"Bill Clinternet", "UsmC2336"},
  };
  const char *_ntpServer = "pool.ntp.org";
  const int _indicatorBrightness = 64;

  // Helpers
  Logger _log(Serial);
  SystemState _state;
  char *_sendSA8Command();
};

#endif // !BalloonController_h
