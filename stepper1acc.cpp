#include <AccelStepper.h>

#define STEP_PIN 32
#define DIR_PIN 33
#define EN_PIN   25

AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

void setup() {
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW);      // Enable A4988

  stepper.setMaxSpeed(1200);       // Maximum speed (steps/second)
  stepper.setAcceleration(100);    // Slow acceleration

  // Rotate clockwise for a very long distance
  stepper.moveTo(1000000000L);
}

void loop() {
  stepper.run();
}