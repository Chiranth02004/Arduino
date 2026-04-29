#define BLYNK_TEMPLATE_ID "TMPL3PwaB3OY_"
#define BLYNK_TEMPLATE_NAME "IOT CAMERA"
#define BLYNK_AUTH_TOKEN "BqmygG9-ZzJqnyKW6v6DUQx8pAqiCf7f"
#include <WebServer.h>
#include <esp_camera.h>
#include "esp_camera.h"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#define CAMERA_MODEL_AI_THINKER
#include "camera_pins.h"

#define PIR 13       // PIR Motion Sensor pin
#define LED 4        // Flash LED on ESP32-CAM

// Fill these:
const char* ssid = "Niggas in parris";
const char* password = "I WANT IT THAT WAYYa";
//char auth[] = "BqmygG9-ZzJqnyKW6v6DUQx8pAqiCf7f";   // Blynk token

String local_IP;

// Forward declaration
//void startCameraServer();


WebServer server(80);

void handle_jpg_stream(void) {
  WiFiClient client = server.client();
  camera_fb_t * fb = esp_camera_fb_get();
  if(!fb) {
    server.send(500, "text/plain", "Camera capture failed");
    return;
  }
  server.sendHeader("Content-Type", "image/jpeg");
  server.sendHeader("Content-Length", String(fb->len));
  client.write(fb->buf, fb->len);
  esp_camera_fb_return(fb);
}

void startCameraServer() {
  server.on("/capture", HTTP_GET, handle_jpg_stream);
  server.begin();
  Serial.println("Camera server started");
}


void takePhoto() {
  digitalWrite(LED, HIGH);
  delay(200);

  uint32_t randNum = random(50000);

  String url = "http://" + local_IP + "/capture?_cb=" + String(randNum);
  Serial.println("Photo URL: " + url);

  Blynk.setProperty(V1, "urls", url);

  digitalWrite(LED, LOW);
  delay(800);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(PIR, INPUT);

  // Camera config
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

  if (psramFound()) {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_VGA;
    config.jpeg_quality = 16;
    config.fb_count = 1;
  }

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed!");
    return;
  }

  // WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  startCameraServer();

  local_IP = WiFi.localIP().toString();
  Serial.println("Stream link: http://" + local_IP);

 Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  // Blynk.begin(auth, ssid, password);
}

void loop() {
  Blynk.run();

  if (digitalRead(PIR) == HIGH) {
    Serial.println("Motion Detected!");
    Blynk.virtualWrite(V2, "⚠ Motion Detected!");
    //Blynk.notify("⚠ Motion Detected!");
    takePhoto();
    delay(4000); // prevent multiple triggers
  }
}
