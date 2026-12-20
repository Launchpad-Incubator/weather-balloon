#include <Arduino.h>

#include "./src/BalloonController/BalloonController.h"

BalloonController balloon();

void setup() {}

void loop() {
  balloon.readSensors();
}
