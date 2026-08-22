#ifndef CAMERA_H
#define CAMERA_H

#include "esp_camera.h"
#include <WiFi.h>

class Camera {
public:
    Camera();
    bool begin();
    void handleStream(); // call repeatedly in loop()

private:
    WiFiServer _server = WiFiServer(80);
    WiFiClient _client;
    void sendFrame(camera_fb_t* fb);
    unsigned long _lastFrameTime = 0;
    const int _frameDelay = 16; // ~60 FPS
};

#endif
