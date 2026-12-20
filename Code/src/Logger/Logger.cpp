/*
 * Logger.cpp - Logging library written as a helper for Launchpad's weather
 * balloon project.
 * Written by Aidan McMillan.
 * Released into the public domain.
 */

#include "Logger.h"

#include "Arduino.h"

#include "HardwareSerial.h"

Logger::Logger(HardwareSerial serial) { _uart = serial }

const char *Logger::_getLogLevelString(LogLevel level) {
  return logLevelStrings[static_cast<int>(level)];
}

void Logger::log(LogLevel severity, const char *task, const char *msg,
                 const char *fmts[] = nullptr) {
  char buf[128];
  snprintf(buf, sizeof(buf), msg, fmts);
  _uart.printf("[%s] [%s] %s\n", _getLogLevelString(severity), task, buf);
}
