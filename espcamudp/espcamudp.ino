#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiUdp.h>

#define CHUNK_LENGTH 1460

// Camera pin definition for AI-Thinker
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

const char* ssid = "ESP FPV";
const char* password = "12345678";

const char* udpAddress = "192.168.4.2";  // Receiver IP (your PC or receiver)
const int udpPort = 8000;

WiFiUDP udp;
bool connected = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Camera configuration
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
  config.frame_size   = FRAMESIZE_CIF;
  config.jpeg_quality = 10;
  config.fb_count     = 2;

  // Initialize camera
  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("❌ Camera init failed");
    return;
  }

  // Start WiFi in AP mode
  Serial.println("📶 Starting AP...");
  WiFi.softAP(ssid, password);
  delay(1000);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("📡 AP IP address: ");
  Serial.println(IP);

  // Start UDP
  udp.begin(IP, udpPort);
  connected = true;
}

void loop() {
  if (!connected) {
    delay(100);
    return;
  }

  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("🚫 Frame capture failed");
    return;
  }

  if (fb->format != PIXFORMAT_JPEG) {
    Serial.println("❌ Not JPEG format");
    esp_camera_fb_return(fb);
    return;
  }

  sendPacketData((const char*)fb->buf, fb->len, CHUNK_LENGTH);
  esp_camera_fb_return(fb);

  delay(50);  // Optional: 20 FPS
}

void sendPacketData(const char* buf, uint16_t len, uint16_t chunkLength) {
  static uint16_t frame_id = 0;
  uint16_t total_chunks = (len + chunkLength - 1) / chunkLength;
  uint8_t packet[CHUNK_LENGTH + 6]; // 6-byte header

  for (uint16_t chunk_id = 0; chunk_id < total_chunks; ++chunk_id) {
    uint16_t offset = chunk_id * chunkLength;
    uint16_t size = (offset + chunkLength <= len) ? chunkLength : (len - offset);

    // Header
    packet[0] = frame_id & 0xFF;
    packet[1] = frame_id >> 8;
    packet[2] = chunk_id & 0xFF;
    packet[3] = chunk_id >> 8;
    packet[4] = total_chunks & 0xFF;
    packet[5] = total_chunks >> 8;

    // Data
    memcpy(packet + 6, buf + offset, size);

    udp.beginPacket(udpAddress, udpPort);
    udp.write(packet, size + 6);
    udp.endPacket();
  }

  frame_id++;
}

