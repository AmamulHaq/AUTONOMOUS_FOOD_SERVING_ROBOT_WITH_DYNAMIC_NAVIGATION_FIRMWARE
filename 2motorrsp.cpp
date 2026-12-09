#include <WiFi.h>
#include <WiFiUdp.h>
#include <AccelStepper.h>

// ==========================================
// PIN CONFIGURATION (Updated)
// ==========================================
#define EN_PIN 23

// Motor 1 (Right)
#define STEP_PIN_RIGHT 18
#define DIR_PIN_RIGHT  19

// Motor 2 (Left)
#define STEP_PIN_LEFT  21
#define DIR_PIN_LEFT   22

AccelStepper stepper_right(AccelStepper::DRIVER, STEP_PIN_RIGHT, DIR_PIN_RIGHT);
AccelStepper stepper_left(AccelStepper::DRIVER, STEP_PIN_LEFT, DIR_PIN_LEFT);

int right_speed = 0;
int left_speed = 0;

// ==========================================
// WIFI SETTINGS
// ==========================================
const char* ssid = "Khanal";
const char* password = "Namaste123";

WiFiUDP udp;
const int localPort = 8888;

struct __attribute__((packed)) velocityPacket {
    float w_left;
    float w_right;
};
velocityPacket vel;

uint8_t incoming_buffer[sizeof(velocityPacket)];

// ==========================================
// SETUP
// ==========================================
void setup() {
  Serial.begin(115200); // Increased baud rate for faster printing

  // 1. Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("Receiver IP: ");
  Serial.println(WiFi.localIP());  // note this IP — put it in sender

  // 2. Start UDP
  udp.begin(localPort);
  Serial.println("UDP listening on port 8888");

  // 3. Enable Pin
  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW); // LOW = Enabled (Active Low)

  // 4. Set Speed and Acceleration (From your code)
  stepper_right.setMaxSpeed(800);       // Maximum speed (steps/second)
  stepper_right.setAcceleration(80);    // Slow acceleration

  stepper_left.setMaxSpeed(800);        // Maximum speed (steps/second)
  stepper_left.setAcceleration(80);     // Slow acceleration
}

// ==========================================
// MAIN LOOP
// ==========================================
void loop() {
  int packetSize = udp.parsePacket();
  
  if(packetSize == sizeof(velocityPacket)){
    udp.read(incoming_buffer, sizeof(velocityPacket));
    memcpy(&vel, incoming_buffer, sizeof(velocityPacket));

    Serial.print("Omega_left=");
    Serial.println(vel.w_left,4);

    Serial.print("Omega_right=");
    Serial.println(vel.w_right,4);

    // Map the incoming values to steps
    right_speed = map(int(vel.w_right), 0.0, 40, 0, 800);
    left_speed = map(int(vel.w_left), 0.0, 40, 0, 800);

    // Apply speeds
    stepper_right.setSpeed(-right_speed);
    stepper_left.setSpeed(left_speed);
  }
  else if (packetSize > 0) {
    Serial.print("Unexpected packet size: ");
    Serial.println(packetSize);
    udp.read(incoming_buffer, min(packetSize, (int)sizeof(incoming_buffer)));
  }
  
  // Run motors continuously
  stepper_right.runSpeed();
  stepper_left.runSpeed();
}
