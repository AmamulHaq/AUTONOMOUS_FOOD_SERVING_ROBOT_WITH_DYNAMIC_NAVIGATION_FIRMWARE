#include <AccelStepper.h>

// --- Pin Configuration ---
#define STEP_PIN 18
#define DIR_PIN  19
#define EN_PIN   23   // Using pin 23 as requested

// Initialize the stepper motor
// DRIVER mode is used because the A4988 handles the motor coil sequencing
AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

// Variables for the Serial Monitor heartbeat
unsigned long lastPrintTime = 0;
const unsigned long printInterval = 1000; // Print a message every 1000 ms (1 second)

void setup() {
  // 1. Start the Serial Monitor at 115200 baud
  Serial.begin(115200);
  
  // Wait for the serial connection to establish (good practice)
  delay(1000); 
  Serial.println("--- ESP32 A4988 Stepper Initialization ---");

  // 2. Set up the Enable pin
  pinMode(EN_PIN, OUTPUT);
  
  // 3. Enable the A4988 driver
  // The A4988 is Active-Low, so pulling it LOW turns the motor ON.
  digitalWrite(EN_PIN, LOW);
  Serial.println("Motor Driver: ENABLED (Pin 23 = LOW)");

  // 4. Set motor speed and acceleration
  stepper.setMaxSpeed(8000);
  stepper.setAcceleration(400);
  
  // 5. Set the initial constant speed
  stepper.setSpeed(600); 
  
  Serial.println("Settings: MaxSpeed = 8000, Acceleration = 400");
  Serial.println("Target Speed: 600 steps/sec");
  Serial.println("Starting motor...");
}

void loop() {
  // This must be called constantly to generate the step pulses.
  // It tells the motor to keep spinning at the speed we set.
  stepper.runSpeed();

  // --- Serial Monitor Heartbeat ---
  // This block prints a message every 1 second without interrupting the motor
  unsigned long currentMillis = millis();
  if (currentMillis - lastPrintTime >= printInterval) {
    lastPrintTime = currentMillis;
    
    // Print the current speed the motor is running at
    Serial.print("Motor is running. Current speed: ");
    Serial.print(stepper.speed());
    Serial.println(" steps/sec.");
  }
}
