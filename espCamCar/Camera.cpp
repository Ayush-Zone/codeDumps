#include "Camera.h"

// AI Thinker ESP32-CAM Pin Definition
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

Camera::Camera(WebServer* server) {
    _server = server;
}

void Camera::handleJPGStream() {
    WiFiClient client = _server->client();
    String header = "HTTP/1.1 200 OK\r\nContent-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";
    _server->sendContent(header);

    while(client.connected()){
        camera_fb_t * fb = esp_camera_fb_get();
        if(!fb) break;

        String frameHeader = "--frame\r\nContent-Type: image/jpeg\r\n\r\n";
        _server->sendContent(frameHeader);
        client.write(fb->buf, fb->len);
        _server->sendContent("\r\n");
        esp_camera_fb_return(fb);
    }
}

void Camera::setup() {
    Serial.println("Initializing Camera...");

    if(!psramFound()){
        Serial.println("PSRAM not found! Streaming may be limited.");
    } else {
        Serial.printf("PSRAM detected! Total: %d, Free: %d\n", ESP.getPsramSize(), ESP.getFreePsram());
    }

    camera_config_t config;
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer   = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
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

    // PSRAM optimized settings
    config.frame_size   = FRAMESIZE_QVGA;
    config.jpeg_quality = 20;
    config.fb_count     = psramFound() ? 2 : 1;

    if(esp_camera_init(&config) != ESP_OK){
        Serial.println("Camera init failed!");
        while(true);
    }

    // Web page with virtual joystick
    _server->on("/", HTTP_GET, [this](){
        String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name='viewport' content='width=device-width, initial-scale=1'>
<style>
#joystick { width:200px; height:200px; background:#ccc; border-radius:50%; position:relative; touch-action:none; }
#stick { width:60px; height:60px; background:#888; border-radius:50%; position:absolute; top:70px; left:70px; }
</style>
</head>
<body>
<h1>ESP32-CAM Car</h1>
<img src='/stream' width='320'><br>
<div id='joystick'><div id='stick'></div></div>
<script>
const stick=document.getElementById('stick');
const joystick=document.getElementById('joystick');
let centerX=joystick.offsetWidth/2-stick.offsetWidth/2;
let centerY=joystick.offsetHeight/2-stick.offsetHeight/2;
let touchId=null;
function sendJoystick(x,y){fetch('/move?x='+x+'&y='+y);}
stick.style.left=centerX+'px';
stick.style.top=centerY+'px';
joystick.addEventListener('touchstart',(e)=>{touchId=e.changedTouches[0].identifier;},false);
joystick.addEventListener('touchmove',(e)=>{
for(let t of e.changedTouches){if(t.identifier===touchId){
let rect=joystick.getBoundingClientRect();
let x=t.clientX-rect.left-stick.offsetWidth/2;
let y=t.clientY-rect.top-stick.offsetHeight/2;
let max=joystick.offsetWidth/2-stick.offsetWidth/2;
x=Math.max(-max,Math.min(x,max));
y=Math.max(-max,Math.min(y,max));
stick.style.left=(centerX+x)+'px';
stick.style.top=(centerY+y)+'px';
let mx=Math.round((x/max)*100);
let my=Math.round((-y/max)*100);
sendJoystick(mx,my);
}}},false);
joystick.addEventListener('touchend',(e)=>{
for(let t of e.changedTouches){if(t.identifier===touchId){stick.style.left=centerX+'px';stick.style.top=centerY+'px';sendJoystick(0,0);touchId=null;}}},false);
</script>
</body>
</html>
)rawliteral";
        _server->send(200,"text/html",html);
    });

    _server->on("/stream", HTTP_GET, [this](){ handleJPGStream(); });
    _server->begin();

    Serial.println("Camera ready!");
}
