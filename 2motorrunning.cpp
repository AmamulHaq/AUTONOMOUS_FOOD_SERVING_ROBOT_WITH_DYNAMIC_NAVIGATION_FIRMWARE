#include <AccelStepper.h>

#define EN_PIN 23
#define STEP_PIN_RIGHT 18
#define DIR_PIN_RIGHT  19
#define STEP_PIN_LEFT  21
#define DIR_PIN_LEFT   22

AccelStepper stepper_right(AccelStepper::DRIVER, STEP_PIN_RIGHT, DIR_PIN_RIGHT);
AccelStepper stepper_left(AccelStepper::DRIVER, STEP_PIN_LEFT, DIR_PIN_LEFT);

// LOWERED THESE NUMBERS FOR SAFE TESTING
const float TARGET_SPEED = 400.0;  
const float ACCELERATION = 200.0;  

void setup() {
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW); // Enable drivers

  stepper_left.setMaxSpeed(TARGET_SPEED);
  stepper_left.setAcceleration(ACCELERATION);
  
  stepper_right.setMaxSpeed(TARGET_SPEED);
  stepper_right.setAcceleration(ACCELERATION);

  stepper_left.move(1000000); 
  stepper_right.move(-1000000); 
}

void loop() {
  stepper_left.run();
  stepper_right.run();
  
  // A tiny delay to let the ESP32 breathe and not overheat the drivers
  delayMicroseconds(50); 
}
