#ifndef CAMERA_H
#define CAMERA_H

#include "esp_camera.h"
#include <WebServer.h>
#include <WiFi.h>

class Camera {
public:
    Camera(WebServer* server);
    void setup();

private:
    WebServer* _server;
    void handleJPGStream();
};

#endif
