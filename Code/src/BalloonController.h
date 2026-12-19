/*
 * BalloonController.h - Controller library for Launchpad's weather balloon
 * project.
 * Written By Aidan McMillan, December 19, 2026
 * Released into the public domain.
 */

#ifndef BalloonController_h

#define BalloonController_h

#include "Arduino.h"

#include "HardwareSerial.h"
#include "time.h"
#include <Adafruit_BMP280.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <TinyGPSPlus.h>
#include <cstdint>

enum class SystemState {
  OK,
  INIT,
  ERR,
};

enum class LogLevel {
  DEBUG,
  INFO,
  WARN,
  ERR,
};

const char *logLevelStrings[] = {"DEBUG", "INFO", "WARN", "ERROR"};

struct NetworkInfo {
  const char *ssid;
  const char *pw;
};

struct SensorReadings {
  float DHT_temp;
  float BMP_temp;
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
  char *formatReadings(SensorReadings);
  void log(LogLevel severity, const char *task, const char *msg,
           const char *fmts[] = nullptr);
  SystemState getState();

private:
  const char *_getLogLevelString(LogLevel level);
  void _setState(SystemState newState);
  SystemState _state;
};

#endif // !BalloonController_h
