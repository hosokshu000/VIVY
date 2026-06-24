#include <SimpleFOC.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_AP";
const char* password = "12345678";

WebServer server(80);

// =====================
// MOTOR (12 magnets → 6 pole pairs)
// =====================
BLDCMotor motor = BLDCMotor(6);

// =====================
// DRIVER (IN1, IN2, IN3)
// GPIO 1,2,3 → driver inputs
// =====================
BLDCDriver3PWM driver = BLDCDriver3PWM(1, 2, 3);

int velocity = 0; // motor velo in rad/s

// =====================
// OPTIONAL SAFETY LIMITS
// =====================
float supply_voltage = 7.4;   // 2S LiPo fully charged
float voltage_limit   = 4.0;   // keep safe for testing

void updateVelocity() {
  String input = server.arg("plain");
  sscanf(input.c_str(), "%d", &velocity);

  String response = "Updating velocity to " + input + " rad/s";
  server.send(200, "text/plain", response);
}

void setup() {
  // Server setup
  Serial.begin(115200);

  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  server.on("/data", HTTP_POST, updateVelocity);

  server.begin();

  // Driver setup
  driver.voltage_power_supply = supply_voltage;
  driver.init();

  // Motor link
  motor.linkDriver(&driver);

  // IMPORTANT SAFETY LIMIT
  motor.voltage_limit = voltage_limit;

  // Open-loop start (safe for bring-up)
  motor.controller = MotionControlType::velocity_openloop;

  motor.init();
}

void loop() {
  server.handleClient(); // Adjust motor according to received command
  motor.move(velocity);
}