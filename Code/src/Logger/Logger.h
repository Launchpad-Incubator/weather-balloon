/*
 * Logger.h - Logging library written as a helper for Launchpad's weather
 * balloon project.
 * Written by Aidan McMillan.
 * Released into the public domain.
 */

#ifndef Logger_h

#define Logger_h

#include "Arduino.h"

#include "HardwareSerial.h"

enum class LogLevel {
  DEBUG,
  INFO,
  WARN,
  ERR,
};

const char *logLevelStrings[] = {"DEBUG", "INFO", "WARN", "ERROR"};

class Logger {
public:
  Logger(HardwareSerial serial);
  void log(LogLevel severity, const char *task, const char *msg,
           const char *fmts[] = nullptr);

private:
  const char *_getLogLevelString(LogLevel level);
  HardwareSerial _uart;
}

#endif // !Logger_h
