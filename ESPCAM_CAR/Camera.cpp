#include "Camera.h"
#include <Arduino.h>

Camera::Camera() {}

bool Camera::begin() {
    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = 5;
    config.pin_d1 = 18;
    config.pin_d2 = 19;
    config.pin_d3 = 21;
    config.pin_d4 = 36;
    config.pin_d5 = 39;
    config.pin_d6 = 34;
    config.pin_d7 = 35;
    config.pin_xclk = 0;
    config.pin_pclk = 22;
    config.pin_vsync = 25;
    config.pin_href = 23;
    config.pin_sscb_sda = 26;
    config.pin_sscb_scl = 27;
    config.pin_pwdn = 32;
    config.pin_reset = -1;
    config.xclk_freq_hz = 20000000;
    config.pixel_format = PIXFORMAT_JPEG;


    config.fb_location = CAMERA_FB_IN_PSRAM;   
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
    config.frame_size = FRAMESIZE_QVGA; // 320x240 for high FPS
    config.jpeg_quality = 35;           // adjust for speed
    config.fb_count = 2; // double buffer


    if (esp_camera_init(&config) != ESP_OK) {
        Serial.println("Camera init failed");
        return false;
    }

    Serial.println("Camera initialized successfully!");
    if (psramFound()) {
        Serial.printf("PSRAM Total: %d, Free: %d\n", ESP.getPsramSize(), ESP.getFreePsram());
    }

    _server.begin();
    Serial.println("MJPEG server started on port 80");
    return true;
}

void Camera::handleStream() {
    // Accept a new client if none is connected
    if (!_client || !_client.connected()) {
        _client = _server.available();
        if (_client) {
            Serial.println("New MJPEG client connected");
            _client.println("HTTP/1.1 200 OK");
            _client.println("Content-Type: multipart/x-mixed-replace; boundary=frame");
            _client.println();
        }
    }

    // Send frames continuously if client connected
    if (_client && _client.connected()) {
        if (millis() - _lastFrameTime >= _frameDelay) {
            _lastFrameTime = millis();

            // Grab frame
            camera_fb_t* fb = esp_camera_fb_get();
            if (!fb) {
                Serial.println("Failed to get frame buffer");
                return;
            }

            sendFrame(fb);
            esp_camera_fb_return(fb);
        }
    }
}

void Camera::sendFrame(camera_fb_t* fb) {
    _client.printf("--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", fb->len);
    _client.write(fb->buf, fb->len);
    _client.print("\r\n");
    Serial.println("Frame sent");
}
