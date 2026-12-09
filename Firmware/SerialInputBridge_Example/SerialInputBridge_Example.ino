/*
  SerialInputBridge - Example Microcontroller Firmware (MPU6050 + Digital/Analog)
  -------------------------------------------------------------------------------
  Demonstrates bidirectional serial communication with Unreal Engine
  BPC_SerialReader component using framed ASCII packets:
 
    Continuous Motion Packet : @M,TiltX,TiltY,TiltZ#
    Discrete & Analog Packet : @S,PrimaryBtn,SecondaryBtn,AnalogChannel#
 
  Reads MPU6050 accelerometer tilt (register 0x3B, scaled to g-force -1.0..1.0)
  for smooth, drift-free X/Y movement control.
 
  Default Wiring (Arduino Uno / Nano):
    - A4 (SDA) : MPU6050 SDA
    - A5 (SCL) : MPU6050 SCL
    - VCC / GND: MPU6050 5V (or 3.3V) & GND
    - A0       : Auxiliary Analog Sensor (Potentiometer / IR / LDR -> Channel 3)
    - D2       : Primary Action Button (wired to GND, INPUT_PULLUP -> Channel 1)
    - D3       : Secondary Action Button (wired to GND, INPUT_PULLUP -> Channel 2)
    - D13      : Built-in LED / Actuator (controlled via SendByteToHardware)
 */

#include <Wire.h>

// Configuration 
const long BAUD_RATE = 9600;
const unsigned long MOTION_INTERVAL_MS = 160; // Matches Unreal polling interval (0.16s)
const int ANALOG_THRESHOLD = 4;              // Minimum delta to trigger '@S' packet
const int MPU_ADDR = 0x68;                   // Default I2C address for MPU6050

// Pin Definitions
const int PIN_ANALOG_AUX = A0;
const int PIN_BTN_PRIMARY = 2;
const int PIN_BTN_SECONDARY = 3;
const int PIN_FEEDBACK_LED = LED_BUILTIN;

// State Tracking 
unsigned long lastMotionTime = 0;
int lastPrimaryState = 0;
int lastSecondaryState = 0;
int lastAnalogAux = -1;

void setup() {
  Serial.begin(BAUD_RATE);
  Wire.begin();

  // Wake up the MPU6050 (writes 0 to PWR_MGMT_1 register 0x6B)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  pinMode(PIN_BTN_PRIMARY, INPUT_PULLUP);
  pinMode(PIN_BTN_SECONDARY, INPUT_PULLUP);
  pinMode(PIN_FEEDBACK_LED, OUTPUT);

  digitalWrite(PIN_FEEDBACK_LED, LOW);
}

void loop() {
  unsigned long currentTime = millis();

  // Continuous Tilt Motion Stream ('@M' Packet)
  if (currentTime - lastMotionTime >= MOTION_INTERVAL_MS) {
    lastMotionTime = currentTime;
    sendTiltMotion();
  }

  // Discrete & Auxiliary Analog Events ('@S' Packet)
  checkAndSendEvents();

  // Hardware Feedback from Unreal (SendByteToHardware)
  handleIncomingFeedback();
}

void sendTiltMotion() {
  // Request 6 bytes starting from ACCEL_XOUT_H (register 0x3B) for tilt orientation
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  if (Wire.available() >= 6) {
    // Combine high and low bytes, then scale raw LSB (16384 LSB/g at +-2g)
    int16_t rawX = (Wire.read() << 8) | Wire.read();
    int16_t rawY = (Wire.read() << 8) | Wire.read();
    int16_t rawZ = (Wire.read() << 8) | Wire.read();

    float tiltX = rawX / 16384.0;
    float tiltY = rawY / 16384.0;
    float tiltZ = rawZ / 16384.0;

    Serial.print("@M,");
    Serial.print(tiltX, 3);
    Serial.print(",");
    Serial.print(tiltY, 3);
    Serial.print(",");
    Serial.print(tiltZ, 3);
    Serial.println("#");
  }
}

void checkAndSendEvents() {
  // Active-LOW buttons inverted so 1 = Pressed, 0 = Released
  int primaryState = (digitalRead(PIN_BTN_PRIMARY) == LOW) ? 1 : 0;
  int secondaryState = (digitalRead(PIN_BTN_SECONDARY) == LOW) ? 1 : 0;
  int analogAux = analogRead(PIN_ANALOG_AUX);

  bool buttonChanged = (primaryState != lastPrimaryState) ||
                       (secondaryState != lastSecondaryState);
  bool analogChanged = abs(analogAux - lastAnalogAux) >= ANALOG_THRESHOLD;

  if (buttonChanged || analogChanged) {
    lastPrimaryState = primaryState;
    lastSecondaryState = secondaryState;
    lastAnalogAux = analogAux;

    Serial.print("@S,");
    Serial.print(primaryState);
    Serial.print(",");
    Serial.print(secondaryState);
    Serial.print(",");
    Serial.print(analogAux);
    Serial.println("#");
  }
}

void handleIncomingFeedback() {
  while (Serial.available() > 0) {
    byte incomingByte = Serial.read();

    // Example: '1' (ASCII 49) or raw byte 1 turns LED ON; '0' (ASCII 48) or 0 turns it OFF
    if (incomingByte == '1' || incomingByte == 1) {
      digitalWrite(PIN_FEEDBACK_LED, HIGH);
    } else if (incomingByte == '0' || incomingByte == 0) {
      digitalWrite(PIN_FEEDBACK_LED, LOW);
    }
  }
}