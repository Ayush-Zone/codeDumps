#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiUdp.h>
#include "Base64.h"   // Arduino Base64 library

// WiFi AP credentials
const char* ssid = "ESP32-CAM";
const char* password = "12345678";

WiFiUDP udp;
#define UDP_PORT 1234

// ---- Camera pins for AI Thinker ESP32-CAM ----
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

#define CHUNK_SIZE 900 // safe Base64 text chunk
uint16_t frameID = 0;  // increments each frame

void setup() {
  Serial.begin(115200);

  // Start WiFi in AP mode
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  Serial.print("AP started. IP: ");
  Serial.println(WiFi.softAPIP());

  udp.begin(UDP_PORT);

  // Camera config
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // --- PSRAM optimized settings ---
  config.fb_location = CAMERA_FB_IN_PSRAM;    // store frames in PSRAM
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;  // avoid frame drops
  config.frame_size = FRAMESIZE_QVGA;          // 640x480 resolution
  config.jpeg_quality = 20;                   // smaller JPEG for faster streaming
  config.fb_count = 20;   

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed");
    while (true);
  }
}

void loop() {
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) return;

  // Convert JPEG to Base64 string
  String b64 = base64::encode(fb->buf, fb->len);
  esp_camera_fb_return(fb);

  frameID++;
  uint16_t totalPackets = (b64.length() + CHUNK_SIZE - 1) / CHUNK_SIZE;

  for (uint16_t i = 0; i < totalPackets; i++) {
    int start = i * CHUNK_SIZE;
    int end = min(start + CHUNK_SIZE, (int)b64.length()); // FIXED: cast to int
    String chunk = b64.substring(start, end);

    // Packet header: 2B frameID, 2B packetID, 2B totalPackets
    uint8_t header[6];
    header[0] = frameID & 0xFF;
    header[1] = (frameID >> 8) & 0xFF;
    header[2] = i & 0xFF;
    header[3] = (i >> 8) & 0xFF;
    header[4] = totalPackets & 0xFF;
    header[5] = (totalPackets >> 8) & 0xFF;

    udp.beginPacket("192.168.4.2", UDP_PORT); // replace with client IP
    udp.write(header, 6);
    udp.print(chunk);  // send Base64 text
    udp.endPacket();
  }

  unsigned long lastPrint = 0;
    // --- Print PSRAM info every second ---
  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    if (psramFound()) {
      Serial.printf("PSRAM Total: %d, Free: %d\n", ESP.getPsramSize(), ESP.getFreePsram());
    }
  }

}



