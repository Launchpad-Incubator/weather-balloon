#include <Arduino.h>

#include "./src/BalloonController/BalloonController.h"

BalloonController balloon();

void vTaskReadSensors( void * pvParameters ) {
  const TickType_t xDelay = 1000 / portTICK_PERIOD_MS;
  int currentIdx = 0;
  char *packets[25];
  
  while (true) {
    currentIdx += 1;
    packets[currentIdx] = balloon.formatReadings(balloon.readSensors());
  
    if currentIdx == 24 {
      balloon.sendData(packets);
      currentIdx = 0;
    }
  
    vTaskDelay(xDelay);
  }
}

void setup() {
  static uint8_t ucParameterToPass;
  TaskHandle_t xHandle = NULL;
  
  xTaskCreate(vTaskReadSensors, "sensorReadTask", STACK_SIZE, &ucParameterToPass, tskIDLE_PRIORITY, &xHandle );
  configASSERT(xHandle);
}

void loop() {}
