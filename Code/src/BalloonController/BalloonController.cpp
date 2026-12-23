/*
 * BalloonController.cpp - Controller library for Launchpad's weather balloon
 * project.
 * Written by Aidan McMillan, December 19, 2026
 * Released into the public domain.
 */

#include "BalloonController.h"

#include "../Logger/Logger.h"

#include "Arduino.h"

#include <Adafruit_BMP280.h>
#include <Adafruit_MCP4728.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <TinyGPSPlus.h>
#include <WiFi.h>
#include <Wire.h>
#include <math.h>

#define DHT22_PIN D2
#define DHTTYPE DHT22

Logger log(Serial);

SystemState BalloonController::getState() { return _state; }

void BalloonController::_setState(SystemState newState) {
  this->_state = newState;

  switch (newState) {
  case SystemState::INIT:
    neopixelWrite(LED_PIN, 0, 0, indicatorBrightness);
    break;
  case SystemState::OK:
    neopixelWrite(LED_PIN, 0, indicatorBrightness, 0);
    break;
  case SystemState::ERR:
    neopixelWrite(LED_PIN, indicatorBrightness, 0, 0);
    break;
  }
}

void BalloonController::_initBMP() {
  if (bmp.begin(0x76) || bmp.begin(0x77)) {
    log.info("bmp280", "Initialized over I2C.");
  } else {
    log.error("bmp280", "Error initializing. Check wiring.");
    _setState(SystemState::ERR);
  }

  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2,
                  Adafruit_BMP280::SAMPLING_X16, Adafruit_BMP280::FILTER_X16,
                  Adafruit_BMP280::STANDBY_MS_500);
}

void BalloonController::_initDHT() {
  Serial1.setRxBufferSize(2048);
  Serial1.begin(115200, SERIAL_8N1, 7, 8, false);

  while (!Serial1.available())
    delay(10);

  dht.begin();
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    log.error(
        "dht22",
        "Error reading data. Check wiring.\nHumidity: %f\nTemperature: %f\n",
        [ h, t ]);
    _setState(SystemState::ERR);
  } else {
    log.info("dht22", "Connected and Sending Data.");
  }
}

void BalloonController::_initMCP() {
  if (!mcp.begin(0x64)) {
    log.error("mcp4728", "Error initializing.");
    _setState(SystemState::ERR);
  }
}

char* BalloonController::_sendSA8Command(char* command) {
  Serial1.print("AT+%s\r\n", command);
  while(!Serial1.available()) { delay(10); }

  String response = Serial1.readStringUntil('\n');
  response.trim();
  return response.substring(1).toCharArray();
}

void BalloonController::_initSA8() {
  Serial1.begin(9600);

  if (_sendSA8Command("DMOCONNECT") != "DMOCONNECT:0") {
    _setState(SystemState::ERR);
    log.error("sa818s", "Error initializing (Failed handshake)");
  }
  _sendSA8Command("DMOSETGROUP");
}

SensorReadings BalloonController::readSensors() {
  float humidity = dht.readHumidity();
  float temperature = bmp.readTemperature();
  float pressure = bmp.readPressure();

  SensorReadings result;

  if (isnan(temperature)) {
    _setState(SystemState:ERR);
    log.error("main", "An error occurred trying to read the BMP");
  }  
  result.temperature = temperature;

  if (isnan(humidity)) {
    _setState(SystemState:ERR);
    log.error("main", "An error occurred trying to read the DHT");
  }
  result.humidity = humidity;

  if (isnan(pressure)) {
    result.pressure = NAN;
    _setState(SystemState:ERR);
    log.error("main", "An error occurred trying to read the BMP");
  } else {
    float hectoPascals = (pressure / 100.0);
    result.pressure = hectoPascals;
  }

  // wind later
  
  if (gps.location.isValid()) {
    double lat = gps.location.lat();
    double lng = gps.location.lng();
    float windDir = fmod(gps.course.deg() + 180, 360);
    result.latitude = lat;
    result.longitude = lng;
    result.wind_dir = windDir;
  } else {
    result.latitude = NAN;
    result.longitude = NAN;
    result.wind_dir = NAN;
    _setState(SystemState:ERR);
    log.error("main", "An error occurred trying to read the GPS");
  }
  
  return result;
}

char* BalloonController::formatReadings(SensorReadings readings) {
  float temperature = readings.temperature;
  float humidity = readings.humidity;
  float pressure = readings.pressure;
  double lat = readings.latitude;
  double lng = readings.longitude;
  float wind_dir = readings.wind_dir;
  //wind later

  char humBuff[16];
  char tempBuff[16];
  char pressBuff[16];
  char latBuff[16] = "...";
  char lngBuff[16] = "...";
  //wind later

  if (!isnan(temperatureC)) {
    snprintf(tempBuff, sizeof(tempBuff), "t%03d", (int)round(temperature * 1.8 + 32) % 1000); 
  }
  if (!isnan(pressure)) {
    snprintf(pressBuff, sizeof(pressBuff), "b%05d", (int)round(pressure * 10) % 100000); 
  }
  if (!isnan(humidity)) {
    snprintf(humBuff, sizeof(humBuff), "h%02d", (int)round(humidity) % 100);
  }
  if (!isnan(lat)) {
    int latDeg = (int)lat;
    double latMin = (fabs(data.latitude) - abs(latDeg)) * 60.0;
    snprintf(latBuff, sizeof(latBuff), "%02d%05.2f%c", abs(latDeg), latMin, (data.latitude >= 0) ? 'N' : 'S';

    int lngDeg = (int)lng;
    double lngMin = (fabs(data.longitude) - abs(lngDeg)) * 60.0;
    snprintf(lngBuff, sizeof(lngBuff), "%02d%05.2f%c", abs(lngDeg), lngMin, (data.longitude >= 0) ? 'E' : 'W';
  }
  //wind later

  char resultBuff[16 + strlen(latBuff) + strlen(lngBuff) + strlen(tempBuff) + strlen(pressBuff) + strlen(humBuff) + 2];
  snprintf(resultBuff, sizeof(resultBuff), "@......z%s/%s_.../...%s%s%s", latBuff, lngBuff, tempBuff, humBuff, pressBuff);

  return resultBuff;
}

void BalloonController::sendData(char *packets[]) {
  // add transmitter and dac and stuff later
}

BalloonController::BalloonController() {
  _setState(SystemState::INIT);

  Serial.begin(115200);

  while (!Serial.available())
    delay(10);

  log.info("main", "Initializing system...");

  Wire.begin();

  _initMCP();
  _initTimeSync();
  _initBMP();
  _initDHT();

  if (getState() == SystemState::ERR) {
    log.error("main", "An error occurred during setup. Halting.");
    while (true)
      delay(100);
  }

  log.info("main", "All systems initialized.");
  _setState(SystemState::OK);
}

void BalloonController::_initTimeSync() {
  WiFi.mode(WIFI_STA);
  log.info("time-sync", "Syncing time...");

  for (int i = 0; i < sizeof(_networks); i++) {
    const net = nets[i];
    log.debug("time-sync", "Attempting to connect to %s", [net.ssid]);
    WiFi.begin(net.pass, net.ssid);

    unsigned long startAttemptTime = millis();

    while (WiFi.status() != WL_CONNECTED &&
           millis() - startAttemptTime < 20000) {
      delay(500);
      Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
      log.info("time-sync", "Connected to %s\n", [WiFi.SSID().c_str()]);
      configTime(0, 0, NTP_SERVER);
      WiFi.disconnect();
      return;
    }

    log.warning("time-sync", "Connection attempt failed to network: %s\n",
                [net.ssid]);
  }

  log.error("time-sync", "All connection attempts failed.");
}
