/*
 * BalloonController.cpp - Controller library for Launchpad's weather balloon
 * project.
 * Written By Aidan McMillan, December 19, 2026
 * Released into the public domain.
 */

#include "BalloonController.h"

#include "Arduino.h"

#include <WiFi.h>
#include <Wire.h>
#include <math.h>

const char *BalloonController::_getLogLevelString(LogLevel level) {
  return logLevelStrings[static_cast<int>(level)];
}

SystemState BalloonController::getState() { return _state; }

void BalloonController::_setState(SystemState newState) {
  this->_state = newState;

  switch (newState) {
  case SystemState::INIT:
    neopixelWrite(LED_PIN, 0, 0, RGB_BRIGHTNESS);
    break;
  case SystemState::OK:
    neopixelWrite(LED_PIN, 0, RGB_BRIGHTNESS, 0);
    break;
  case SystemState::ERR:
    neopixelWrite(LED_PIN, RGB_BRIGHTNESS, 0, 0);
    break;
  }
}

BalloonController::BalloonController() {
  Serial.begin(115200);

  while (!Serial.available())
    delay(10);

  _setState(SystemState::INIT);

  pinMode(3, OUTPUT);
  digitalWrite(3, LOW);

  log(LogLevel::INFO, "main", "Initializing system...");

  Wire.begin();

  if (bmp.begin(0x76) || bmp.begin(0x77)) {
    printLog(LogLevel::INFO, "bmp280", "Initialized over I2C.");
  } else {
    printLog(LogLevel::ERR, "bmp280", "Error initializing. Check wiring.");
    setState(SystemState::ERR);
    while (1)
      delay(10);
  }

  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2,
                  Adafruit_BMP280::SAMPLING_X16, Adafruit_BMP280::FILTER_X16,
                  Adafruit_BMP280::STANDBY_MS_500);

  Serial1.setRxBufferSize(2048);
  Serial1.begin(115200, SERIAL_8N1, 7, 8, false);

  delay(3000);
  dht.begin();
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    printLog(LogLevel::ERR, "dht22", "Error reading data. Check wiring.");
    printLog(LogLevel::ERR, "dht22", "Humidity: %s", [char(h)]);
    printLog(LogLevel::ERR, "dht22", "Temperature: %f\n", [h]);
    setState(SystemState::ERR);
  } else {
    printLog(LogLevel::INFO, "dht22", "DHT22 Connected and Sending Data.");
  }

  WiFi.mode(WIFI_STA);
  connectWiFi(networks);

  xTaskCreatePinnedToCore(this->_reconnectTaskWrapped, "network", 4096, nullptr,
                          1, nullptr, 0);

  printLog(LogLevel::INFO, "main", "All systems initialized.");
}

void BalloonController::connectWiFi(const NetworkInfo nets[], int to_ms) {
  for (int i = 0; i < sizeof(nets); i++) {
    printLog(LogLevel::DEBUG, "network", "Trying %s", [nets[i].ssid]);
    WiFi.begin(nets[i].pass, nets[i].ssid);

    unsigned long startAttemptTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startAttemptTime < 20000) {
      delay(500);
      Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
      printLog(LogLevel::INFO, "network", "Connected to %s\n",
               WiFi.SSID().c_str());
      configTime(0, 0, NTP_SERVER);
      return;
    }

    printLog(LogLevel::WARN, "network",
             "Connection attempt failed to network: %s\n", nets[i].ssid);
  }

  printLog(LogLevel::ERR, "network", "All connection attempts failed.");
}

void BalloonController::log(LogLevel severity, const char *task,
                            const char *msg, const char *fmts[] = nullptr) {
  char buf[128];
  snprintf(buf, sizeof(buf), msg, fmts);
  Serial.printf("[%s] [%s] %s\n", _getLogLevelString(severity), task, buf);
}
