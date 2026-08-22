#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiUdp.h>

// -------------------- WiFi AP Configuration --------------------
const char* ssid = "ESP32-CAM";        // AP name
const char* password = "12345678";     // AP password
WiFiUDP udp;
#define UDP_PORT 1234
#define CLIENT_IP "192.168.4.2"        // replace with your client IP

// -------------------- Camera Pins (AI-Thinker ESP32-CAM) --------------------
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM     0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM       5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// -------------------- Streaming Configuration --------------------
#define CHUNK_SIZE 1024                  // Max safe UDP packet size
QueueHandle_t frameQueue;               // Queue to pass camera frames between cores

unsigned long lastPrint = 0;            // For PSRAM info
uint16_t frameID = 0;                   // Frame counter

// -------------------- Initialize Camera --------------------
void initCamera() {
  camera_config_t config;

  // LEDC configuration
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  // Camera pins
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;

  // Camera settings
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_VGA;        // QVGA = stable
  config.jpeg_quality = 25;                  // Adjust for faster streaming
  config.fb_location = CAMERA_FB_IN_PSRAM;   // Use PSRAM for buffers
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_count = 5;                        // 2 frame buffers for dual-core

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed!");
    while(true);
  }
}

// -------------------- Send single frame via UDP --------------------
void sendFrameUDP(camera_fb_t* fb, uint16_t frameID) {
  uint16_t totalPackets = (fb->len + CHUNK_SIZE - 1) / CHUNK_SIZE;

  for (uint16_t i = 0; i < totalPackets; i++) {
    int offset = i * CHUNK_SIZE;
    int size = (i == totalPackets - 1) ? (fb->len - offset) : CHUNK_SIZE;

    udp.beginPacket(CLIENT_IP, UDP_PORT);
    udp.write((uint8_t*)&frameID, sizeof(frameID));
    udp.write((uint8_t*)&i, sizeof(i));
    udp.write((uint8_t*)&totalPackets, sizeof(totalPackets));
    udp.write(fb->buf + offset, size);
    udp.endPacket();

    // -------------------- Critical WiFi yield --------------------
    delayMicroseconds(1000); // Allow WiFi timers to run
  }
}

// -------------------- Core 0: Capture Task --------------------
void captureTask(void* pvParameters) {
  for (;;) {
    camera_fb_t* fb = esp_camera_fb_get();     // Capture frame
    if (fb) {
      xQueueSend(frameQueue, &fb, portMAX_DELAY);
    }
    vTaskDelay(1 / portTICK_PERIOD_MS); // yield to WiFi task
  }
}

// -------------------- Core 1: Send Task --------------------
void sendTask(void* pvParameters) {
  camera_fb_t* fb;
  for (;;) {
    if (xQueueReceive(frameQueue, &fb, portMAX_DELAY) == pdTRUE) {
      frameID++;
      sendFrameUDP(fb, frameID);
      esp_camera_fb_return(fb);

      // -------------------- Optional PSRAM print --------------------
      if (millis() - lastPrint > 1000) {
        lastPrint = millis();
        if (psramFound()) {
          Serial.printf("PSRAM Total: %d, Free: %d\n", ESP.getPsramSize(), ESP.getFreePsram());
        }
      }
    }
  }
}

// -------------------- Arduino Setup --------------------
void setup() {
  Serial.begin(115200);

  // Start AP with max 1 client
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password, 1, 0, 1);
  WiFi.setSleep(false);
  WiFi.setTxPower(WIFI_POWER_21dBm);
  Serial.print("AP started. IP: "); 
  Serial.println(WiFi.softAPIP());

  // -------------------- Wait for client connection --------------------
  Serial.println("Waiting for client to connect...");
  while (WiFi.softAPgetStationNum() == 0) delay(100);
  delay(500); // Allow DHCP and AP timers to stabilize
  Serial.println("Client connected, starting streaming...");

  // Start UDP
  udp.begin(UDP_PORT);

  // Initialize camera
  initCamera();

  // Create frame queue (2 frames max)
  frameQueue = xQueueCreate(4, sizeof(camera_fb_t*));

  // -------------------- Create Dual-Core Tasks --------------------
  xTaskCreatePinnedToCore(captureTask, "CaptureTask", 10000, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(sendTask, "SendTask", 10000, NULL, 1, NULL, 1);
}

// -------------------- Arduino Loop --------------------
void loop() {
  // Empty: everything handled by tasks
}
