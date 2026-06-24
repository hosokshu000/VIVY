#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_AP";
const char* password = "12345678";

int r = 0;
int g = 0;
int b = 0;

int rPin = 1;
int gPin = 4;
int bPin = 3;

WebServer server(80);

void handleData() {
  String input = server.arg("plain");
  sscanf(input.c_str(), "%d %d %d", &r, &g, &b);

  String response = "Received RGB Command: " + input;
  server.send(200, "text/plain", response);

  analogWrite(rPin, r);
  analogWrite(gPin, g);
  analogWrite(bPin, b);
}

void setup() {
  Serial.begin(115200);

  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  server.on("/data", HTTP_POST, handleData);

  server.begin();
}

void loop() {
  server.handleClient();
}