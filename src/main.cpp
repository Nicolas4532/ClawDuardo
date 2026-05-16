#include <Arduino.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <WebServer.h>
#include <SPIFFS.h>

const char* ssid     = "Valles Home";
const char* password = "CMDMT01265";

const int PIN_SERVO1 = 18;
const int PIN_SERVO2 = 19;
const int PIN_SERVO3 = 21;
int posicion1 = 0;
int posicion2 = 90;
int posicion3 = 90;

Servo miServo1;
Servo miServo2;
Servo miServo3;
WebServer server(80);

void setup() {
  Serial.begin(115200);
  SPIFFS.begin(true);
  
  miServo1.attach(PIN_SERVO1, 500, 2400);
  miServo2.attach(PIN_SERVO2, 500, 2400);
  miServo3.attach(PIN_SERVO3, 500, 2400);
  miServo1.write(posicion1);
  miServo2.write(posicion2);
  miServo3.write(posicion3);

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConectado! IP: " + WiFi.localIP().toString());

  server.on("/", [](){
    File f = SPIFFS.open("/index.html", "r");
    server.streamFile(f, "text/html");
    f.close();
  });

  server.on("/mover", [](){
    String dir = server.arg("dir");
    if (dir == "der") posicion1 = min(180, posicion1 + 15);
    if (dir == "izq") posicion1 = max(0,   posicion1 - 15);
    miServo1.write(posicion1);
    server.send(200, "application/json", "{\"pos\":" + String(posicion1) + "}");
  });

  server.on("/pos", [](){
    String val = server.arg("v");
    posicion1 = constrain(val.toInt(), 0, 120);
    miServo1.write(posicion1);
    server.send(200, "text/plain", "ok");
  });

  server.on("/pos2", [](){
    String val = server.arg("v");
    posicion2 = constrain(val.toInt(), 0, 180);
    miServo2.write(posicion2);
    server.send(200, "text/plain", "ok");
  });

  server.on("/pos3", [](){
    String val = server.arg("v");
    posicion3 = constrain(val.toInt(), 0, 180);
    miServo3.write(posicion3);
    server.send(200, "text/plain", "ok");
  });
server.on("/all", [](){
    String v1 = server.arg("v1");
    String v2 = server.arg("v2");
    String v3 = server.arg("v3");
    if(v1.length()) { posicion1 = constrain(v1.toInt(), 0, 120); miServo1.write(posicion1); }
    if(v2.length()) { posicion2 = constrain(v2.toInt(), 0, 180); miServo2.write(posicion2); }
    if(v3.length()) { posicion3 = constrain(v3.toInt(), 0, 180); miServo3.write(posicion3); }
    server.send(200, "text/plain", "ok");
});
  server.begin();
}

void loop() {
  server.handleClient();
}