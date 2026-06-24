#include <SimpleFOC.h>

// =====================
// MOTOR (12 magnets → 6 pole pairs)
// =====================
BLDCMotor motor = BLDCMotor(6);

// =====================
// DRIVER (IN1, IN2, IN3)
// GPIO 1,2,3 → driver inputs
// =====================
BLDCDriver3PWM driver = BLDCDriver3PWM(1, 2, 3);

// =====================
// OPTIONAL SAFETY LIMITS
// =====================
float supply_voltage = 7.4;   // 2S LiPo fully charged
float voltage_limit   = supply_voltage;   // keep safe for testing

void setup() {
  driver.pwm_frequency = 20000;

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
  motor.initFOC();
}

void loop() {
  motor.loopFOC();
  // Open-loop spin (rad/s)
  motor.move(10);
}