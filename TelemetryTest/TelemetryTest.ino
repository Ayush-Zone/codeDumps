#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

#include "MavlinkTelemetry.h"

MavlinkTelemetry telemetry(D7, D8, 9600, IPAddress(192, 168, 4, 2), 9000);


// ========== Configuration ==========
// PPM Configuration
#define CPU_MHZ 80                  // ESP8266 clock speed
#define CHANNEL_NUMBER 8            // Number of PPM channels
#define CHANNEL_DEFAULT_VALUE 1100  // Default servo position (µs)
#define FRAME_LENGTH 22500          // Total PPM frame length (µs)
#define PULSE_LENGTH 300            // Pulse width (µs)
#define onState 0                   // Signal polarity (0=negative, 1=positive)
#define sigPin 2                    // PPM output pin (D4)
// #define DEBUGPIN 4               // Optional debug pin (D2)
#define STATUS_LED 0  // Status LED pin (D3)

// Network Configuration
const char* ssid = "ESP8266-UDP";
const char* password = "12345678";
const unsigned int localPort = 8888;  // UDP port to listen on

// Failsafe Configuration
const unsigned long failsafeTimeout = 1000;  // 1 second failsafe timeout
const int failsafeValues[CHANNEL_NUMBER] = { 900, 1500, 1500, 1500, 1100, 1100, 1100, 1100 };

// ========== Global Variables ==========
WiFiUDP udp;
char incomingPacket[256];  // Buffer for incoming UDP data (+1 for null terminator)

// PPM Variables (volatile for ISR access)
volatile unsigned long next;
volatile int ppm[CHANNEL_NUMBER];
volatile unsigned long lastPacketTime = 0;
volatile bool failsafeActive = false;

// ========== Function Declarations ==========
void IRAM_ATTR ppmISR();
void applyFailsafe();
void updatePPMChannels(const int newValues[CHANNEL_NUMBER]);
void printChannels();
void updateStatusLED();

// ========== Setup ==========
void setup() {
  Serial.begin(115200);
  while (!Serial)
    ;  // Wait for serial port to connect (for debugging)

  // Initialize PPM output
  pinMode(sigPin, OUTPUT);
  digitalWrite(sigPin, !onState);


  // Initialize status LED
  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(STATUS_LED, LOW);  // Start with LED off

  // Start WiFi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  // Start UDP server
  udp.begin(localPort);
  Serial.printf("Listening on UDP port %d\n", localPort);

  // Initialize PPM generator
  noInterrupts();
  timer0_isr_init();
  timer0_attachInterrupt(ppmISR);
  next = ESP.getCycleCount() + 1000;
  timer0_write(next);

  // Set default channel values
  for (int i = 0; i < CHANNEL_NUMBER; i++) {
    ppm[i] = CHANNEL_DEFAULT_VALUE;
  }
  interrupts();
}

// ========== Main Loop ==========
void loop() {


  telemetry.update();  // Read MAVLink and send data


  // Check for incoming UDP packets
  int packetSize = udp.parsePacket();
  if (packetSize) {
    int len = udp.read(incomingPacket, sizeof(incomingPacket) - 1);
    if (len > 0) {
      incomingPacket[len] = '\0';  // Null-terminate
      lastPacketTime = millis();   // Reset failsafe timer

      // If we were in failsafe, exit it
      if (failsafeActive) {
        failsafeActive = false;
        Serial.println("Exiting failsafe mode");
        digitalWrite(STATUS_LED, HIGH);  // Turn LED on when receiving data
      }

      // Parse CSV into integers
      int channels[CHANNEL_NUMBER] = { 0 };
      int index = 0;
      char* token = strtok(incomingPacket, ",");

      while (token != NULL && index < CHANNEL_NUMBER) {
        // Map input range (0-200) to standard RC range (1000-2000µs)
        channels[index] = constrain(map(atoi(token), 0, 200, 1000, 2000), 1000, 2000);
        token = strtok(NULL, ",");
        index++;
      }

      // Update PPM channels
      updatePPMChannels(channels);
      // printChannels();
    }
  }

  // Check for failsafe condition
  if (!failsafeActive && (millis() - lastPacketTime > failsafeTimeout)) {
    failsafeActive = true;
    applyFailsafe();
    digitalWrite(STATUS_LED, LOW);  // Turn LED off when in failsafe
    Serial.println("Failsafe activated!");
  }

  delay(1);  // Small delay to prevent watchdog reset
}

// ========== PPM Interrupt Service Routine ==========
void IRAM_ATTR ppmISR() {
  static boolean state = true;
  static byte currentChannel = 0;
  static unsigned int frameRemainder = 0;

  if (state) {  // Start of pulse
    digitalWrite(sigPin, onState);
    next += (PULSE_LENGTH * CPU_MHZ);
    state = false;
  } else {  // End of pulse
    digitalWrite(sigPin, !onState);
    state = true;

    if (currentChannel >= CHANNEL_NUMBER) {
      // End of frame - add sync gap
      currentChannel = 0;
      frameRemainder += PULSE_LENGTH;
      next += ((FRAME_LENGTH - frameRemainder) * CPU_MHZ);
      frameRemainder = 0;
      // digitalWrite(DEBUGPIN, !digitalRead(DEBUGPIN));  // Toggle debug pin
    } else {
      // Normal channel pulse
      next += ((ppm[currentChannel] - PULSE_LENGTH) * CPU_MHZ);
      frameRemainder += ppm[currentChannel];
      currentChannel++;
    }
  }
  timer0_write(next);
}

// ========== Helper Functions ==========
void updatePPMChannels(const int newValues[CHANNEL_NUMBER]) {
  noInterrupts();
  for (int i = 0; i < CHANNEL_NUMBER; i++) {
    ppm[i] = newValues[i];
  }
  interrupts();
}

void applyFailsafe() {
  noInterrupts();
  for (int i = 0; i < CHANNEL_NUMBER; i++) {
    ppm[i] = failsafeValues[i];
  }
  interrupts();
}

void printChannels() {
  Serial.print("Channels: ");
  for (int i = 0; i < CHANNEL_NUMBER; i++) {
    Serial.print(ppm[i]);
    if (i < CHANNEL_NUMBER - 1) Serial.print(", ");
  }
  Serial.println();
}