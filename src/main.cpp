#include <Arduino.h>
#include <Wire.h>
#include "MAX30105.h"

MAX30105 particleSensor;
volatile uint32_t ppg;
uint8_t ecg_pin;
uint8_t max_interrupt();
int ecg;
unsigned long ppg_timestamp;
unsigned long ecg_timestamp;
long time_interval = 5000;
unsigned long current_time;
unsigned long previous_time = micros();


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(400);
  Serial.println("Initializing...");

  if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) //Use default I2C port, 400kHz speed
  {
    Serial.println("MAX30105 was not found. Please check wiring/power. ");
    while (1);
  }

  byte ledBrightness = 0x1F; //Options: 0=Off to 255=50mA
  byte sampleAverage = 1; //Options: 1, 2, 4, 8, 16, 32
  byte ledMode = 3; //Options: 1 = Red only, 2 = Red + IR, 3 = Red + IR + Green
  int sampleRate = 200; //Options: 50, 100, 200, 400, 800, 1000, 1600, 3200
  int pulseWidth = 411; //Options: 69, 118, 215, 411
  int adcRange = 2048; //Options: 2048, 4096, 8192, 16384

  particleSensor.setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange); //Configure sensor with these settings

  const byte avgAmount = 64;
  long baseValue = 0;
  for (byte x = 0 ; x < avgAmount ; x++)
  {
    baseValue += particleSensor.getIR(); //Read the IR value
  }
  baseValue /= avgAmount;

  //Pre-populate the plotter so that the Y scale is close to IR values
  for (int x = 0 ; x < 500 ; x++)
    Serial.println(baseValue);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println(particleSensor.getIR());

  particleSensor.check();
  while (particleSensor.available()) {
    ppg = particleSensor.getGreen();
    ppg_timestamp = micros();

    ecg_pin = A5;
    ecg = analogRead(ecg_pin);
    ecg_timestamp = micros();

    Serial.printf("%d,%d,%d,%d\n", ppg_timestamp, ppg, ecg_timestamp, ecg);

    current_time = micros();

    if (current_time - previous_time > time_interval) {
      particleSensor.nextSample();
      previous_time = current_time;
    }
    
  }

}