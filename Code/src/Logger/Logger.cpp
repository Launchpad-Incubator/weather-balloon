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

void Logger::debug(const char *task, const char *msg,
                   const char *fmts[] = nullptr) {
  _log(LogLevel::DEBUG, task, msg, fmts)
}

void Logger::info(const char *task, const char *msg,
                  const char *fmts[] = nullptr) {
  _log(LogLevel::INFO, task, msg, fmts)
}

void Logger::warning(const char *task, const char *msg,
                     const char *fmts[] = nullptr) {
  _log(LogLevel::WARN, task, msg, fmts)
}

void Logger::error(const char *task, const char *msg,
                   const char *fmts[] = nullptr) {
  _log(LogLevel::ERR, task, msg, fmts)
}

void Logger::_log(LogLevel severity, const char *task, const char *msg,
                  const char *fmts[] = nullptr) {
  char buf[128];
  snprintf(buf, sizeof(buf), msg, fmts);
  _uart.printf("[%s] [%s] %s\n", _getLogLevelString(severity), task, buf);
}

const char *Logger::_getLogLevelString(LogLevel level) {
  return logLevelStrings[static_cast<int>(level)];
}
