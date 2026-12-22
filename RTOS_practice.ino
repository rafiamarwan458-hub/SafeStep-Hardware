#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <HCSR04.h>

#define Buzzer_dist 5
#define Buzzer_water 18

int sensorPin = 4;
int sensorValue = 0;

byte triggerPin = 15;
byte echoPin = 21;

void distance_task(void* pvparameters) {
  while (1) {
    double* distances = HCSR04.measureDistanceCm();

    Serial.print("1: ");
    Serial.print("Distance:");
    Serial.print(distances[0]);
    Serial.println(" cm");

    double distance = distances[0];

    if (distance > 0 && distance <= 60) {
      digitalWrite(Buzzer_dist, HIGH);
      Serial.println("Distance_buzzer ON");
      vTaskDelay(pdMS_TO_TICKS(distance * 20));
      digitalWrite(Buzzer_dist, LOW);
      Serial.println("Distance_buzzer OFF");
    } else {
      digitalWrite(Buzzer_dist, HIGH);
      Serial.println("Distance_buzzer OFF");
    }

    vTaskDelay(pdMS_TO_TICKS(250));
  }
}

void water_task(void* pvparameter) {
  while(1) {
    sensorValue = analogRead(sensorPin);
    Serial.println("Water:");
    Serial.println(sensorValue);
    if(sensorValue > 500){
      digitalWrite(Buzzer_water, LOW);
      Serial.println("Water_Buzzer ON");
      vTaskDelay(pdMS_TO_TICKS(500));
      digitalWrite(Buzzer_water, HIGH);
      Serial.println("Water_buzzer OFF");
    }
    vTaskDelay(pdMS_TO_TICKS(300));
  }
}

void setup() {
  Serial.begin(115200);
  HCSR04.begin(triggerPin, echoPin);

  pinMode(Buzzer_dist, OUTPUT);
  digitalWrite(Buzzer_dist, HIGH);

  pinMode(Buzzer_water, OUTPUT);
  digitalWrite(Buzzer_water, HIGH);

  xTaskCreate(distance_task, "distance_task_created", 1024, NULL, 1, NULL);

  xTaskCreate(water_task, "water_task_create", 1024, NULL, 1, NULL);
}

void loop() {
}
