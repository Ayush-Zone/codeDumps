#include <ESP8266WiFi.h>
#include "UdpReceiver.h"
#include <NTPClient.h>

// Your home Wi-Fi credentials
const char* stassid = "Galaxy S21 FE 5G";
const char* stapassword = "12345678";

// NTP client setup
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000);  // IST (UTC+5:30)


//RX channels
int R = 0;
int G = 0;
int B = 0;

// Define the RGB pins connected to MOSFET gates
int redPin = 12;
int greenPin = 14;
int bluePin = 13;

bool lightOn = false;

const char* ssid = "Smart RGB LED";
const char* password = "12345678";

UdpReceiver udpRx(8888);

void setup() {
  Serial.begin(115200);
  // STA+AP Mode
  WiFi.mode(WIFI_AP_STA);

  // Connect to home Wi-Fi (STA)
  WiFi.begin(stassid, stapassword);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(".");
  }
  Serial.println("\nConnected to WiFi");
  Serial.print("STA IP: ");
  Serial.println(WiFi.localIP());

  WiFi.softAP(ssid, password);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  // Start NTP
  timeClient.begin();

  // Init UDP
  udpRx.begin();

  // Set pins as output
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  analogWriteRange(255);

  // Initialize with LED off
  analogWrite(redPin, 0);
  analogWrite(greenPin, 0);
  analogWrite(bluePin, 0);

  // Example: Cycle through colors
  setColor(255, 0, 0);  // Red
  delay(1000);
  setColor(0, 255, 0);  // Green
  delay(1000);
  setColor(0, 0, 255);  // Blue
  delay(1000);
  setColor(255, 255, 255);  // White
  delay(1000);
}

void loop() {

  timeClient.update();

  Serial.println(timeClient.getFormattedTime());

  if (udpRx.receive()) {
    R = udpRx.getChannel(0);
    G = udpRx.getChannel(1);
    B = udpRx.getChannel(2);

    Serial.printf("Values Red: %d, Green: %d Blue: %d\n", R, G, B);
    setColor(R, G, B);
    lightOn = (R + G + B > 0);

  } else {  // Turn on light at 19:00
    if (timeClient.getHours() == 19 && timeClient.getMinutes() == 0 && !lightOn) {
      setColor(255, 180, 100);  // warm light
      lightOn = true;
    }

    // Turn off light at 23:00
    if (timeClient.getHours() == 23 && timeClient.getMinutes() == 0 && lightOn) {
      setColor(0, 0, 0);  // turn off
      lightOn = false;
    }
  }

  delay(10);
}

// Set RGB color (values 0-255)
void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}
