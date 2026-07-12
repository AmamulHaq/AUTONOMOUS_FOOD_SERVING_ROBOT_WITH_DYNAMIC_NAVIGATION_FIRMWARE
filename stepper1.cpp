#include <AccelStepper.h>
#define EN_PIN 25
AccelStepper stepper(AccelStepper::DRIVER, 32, 33);

void setup() {
  stepper.setMaxSpeed(8000);
  stepper.setAcceleration(400);
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW);
}

void loop() {
  stepper.setSpeed(600);
  stepper.runSpeed();
}