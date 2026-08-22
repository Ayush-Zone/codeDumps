#include "esp_camera.h"
#include <WiFi.h>
#include <WebServer.h>

// --- WiFi Access Point credentials ---
const char* ssid = "ESP-CAM";
const char* password = "12345678";

// --- AI THINKER ESP32-CAM Pin Definition ---
#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27

#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22

WebServer server(80);
unsigned long lastPrint = 0;

// --- MJPEG stream handler ---
unsigned long lastFrameTime = 0;
int frameCount = 0;
float fps = 0;
unsigned long totalLatency = 0;

void handle_jpg_stream() {
  WiFiClient client = server.client();
  String response = "HTTP/1.1 200 OK\r\n";
  response += "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";
  server.sendContent(response);

  while (client.connected()) {
    unsigned long tStart = millis();  // frame start

    camera_fb_t* fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Frame capture failed!");
      break;
    }

    response = "--frame\r\n";
    response += "Content-Type: image/jpeg\r\n\r\n";
    server.sendContent(response);

    client.write(fb->buf, fb->len);
    server.sendContent("\r\n");

    esp_camera_fb_return(fb);

    if (!client.connected()) break;  // stop if client disconnected

    unsigned long tEnd = millis();
    unsigned long frameLatency = tEnd - tStart;

    // accumulate latency
    totalLatency += frameLatency;
    frameCount++;

    // ---- report once per second ----
    if (millis() - lastFrameTime >= 1000) {
      fps = frameCount * 1000.0 / (millis() - lastFrameTime);
      float avgLatency = (frameCount > 0) ? (totalLatency / (float)frameCount) : 0;

      Serial.printf("FPS: %.2f | Avg Latency: %.2f ms\n", fps, avgLatency);

      // reset counters
      lastFrameTime = millis();
      frameCount = 0;
      totalLatency = 0;
    }
  }
}


// --- Start web server ---
void startCameraServer() {
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", "<h1>ESP32-CAM Stream</h1><img src=\"/stream\">");
  });
  server.on("/stream", HTTP_GET, handle_jpg_stream);
  server.begin();
}

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  // --- Start WiFi in AP mode ---
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  WiFi.setTxPower(WIFI_POWER_19_5dBm);  // max TX power
  Serial.print("AP started. Connect to WiFi SSID: ");
  Serial.println(ssid);
  Serial.print("Password: ");
  Serial.println(password);
  Serial.print("Visit: http://");
  Serial.println(WiFi.softAPIP());

  // --- Camera configuration ---
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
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
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // --- PSRAM optimized settings ---
  config.fb_location = CAMERA_FB_IN_PSRAM;    // store frames in PSRAM
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;  // avoid frame drops
  config.frame_size = FRAMESIZE_QVGA;         // 640x480 resolution
  config.jpeg_quality = 20;                   // smaller JPEG for faster streaming
  config.fb_count = 2;                        // number of frame buffers



  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    while (true)
      ;
  }

  Serial.println("Camera initialized successfully!");

  // Print PSRAM info
  if (psramFound()) {
    Serial.printf("PSRAM detected! Total: %d bytes, Free: %d bytes\n", ESP.getPsramSize(), ESP.getFreePsram());
  } else {
    Serial.println("PSRAM not found! Streaming may be limited.");
  }

  startCameraServer();
  Serial.println("Camera ready! Open the above IP in browser.");
}

void loop() {
  server.handleClient();

  // --- Print PSRAM info every second ---
  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    if (psramFound()) {
      Serial.printf("PSRAM Total: %d, Free: %d\n", ESP.getPsramSize(), ESP.getFreePsram());
    }
  }
}
