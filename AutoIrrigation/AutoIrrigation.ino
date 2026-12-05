/*
 * Arduino Automatic Irrigation System (AND Control Logic)
 *
 * Hardware:
 *  - Arduino Uno
 *  - 3x Capacitive Soil Moisture Sensors V1.2 (A0, A1, A2)
 *  - 3-Channel 12V Relay Module (Channel 1 on D7; Channels 2 & 3 unused)
 *  - 1x 12V DC Water Pump
 *
 * Control Logic:
 *  The water pump turns ON ONLY IF all three soil moisture sensors
 *  simultaneously read 40% or below (AND condition). If any single
 *  sensor reads above 40%, the pump turns OFF immediately.
 */

// ============================================================================
// Pin Configuration
// ============================================================================
const uint8_t SENSOR1_PIN = A0;
const uint8_t SENSOR2_PIN = A1;
const uint8_t SENSOR3_PIN = A2;
const uint8_t PUMP_RELAY_PIN = 7;  // Relay Channel 1

// ============================================================================
// Relay Configuration
// ============================================================================
// Set to true for Active-LOW relay modules (most optocoupler modules: LOW = ON).
// Set to false for Active-HIGH relay modules (HIGH = ON).
const bool RELAY_ACTIVE_LOW = true;

const uint8_t RELAY_ON  = RELAY_ACTIVE_LOW ? LOW  : HIGH;
const uint8_t RELAY_OFF = RELAY_ACTIVE_LOW ? HIGH : LOW;

// ============================================================================
// Irrigation & Sampling Settings
// ============================================================================
const int MOISTURE_THRESHOLD = 40;        // Pump turns ON when ALL sensors <= 40%
const uint8_t ADC_SAMPLES = 10;           // Samples averaged per sensor reading
const unsigned long READ_INTERVAL_MS = 1000;  // Monitoring interval (1 second)

// Set to true to keep the pump OFF while reading raw ADC values for calibration.
const bool CALIBRATION_MODE = false;

// ============================================================================
// Sensor Calibration Values (Capacitive Soil Moisture Sensor V1.2 on 5V Uno)
// ============================================================================
// Higher raw value = drier soil (in open air).
// Lower raw value  = wetter soil (submerged in water up to the white line).
// Replace these defaults with your own measured values for each sensor.
const int SENSOR1_DRY = 590;
const int SENSOR1_WET = 280;

const int SENSOR2_DRY = 590;
const int SENSOR2_WET = 280;

const int SENSOR3_DRY = 590;
const int SENSOR3_WET = 280;

// ============================================================================
// Runtime State
// ============================================================================
bool pumpRunning = false;
unsigned long lastReadTime = 0;

// ============================================================================
// Helper Functions
// ============================================================================

// Reads an analog pin multiple times and returns the averaged raw ADC value.
int readAveragedAnalog(uint8_t pin) {
  long total = 0;
  for (uint8_t i = 0; i < ADC_SAMPLES; i++) {
    total += analogRead(pin);
    delay(5);
  }
  return static_cast<int>(total / ADC_SAMPLES);
}

// Converts a raw analog reading to a calibrated moisture percentage (0% - 100%).
int rawToMoisturePercent(int rawValue, int dryValue, int wetValue) {
  if (dryValue == wetValue) {
    return 0;
  }
  long mapped = map(rawValue, dryValue, wetValue, 0, 100);
  return constrain(static_cast<int>(mapped), 0, 100);
}

// Safely controls Relay Channel 1 for the 12V water pump.
void setPumpState(bool turnOn) {
  pumpRunning = turnOn;
  digitalWrite(PUMP_RELAY_PIN, turnOn ? RELAY_ON : RELAY_OFF);
}

// ============================================================================
// Setup
// ============================================================================
void setup() {
  // Initialize relay pin to OFF before setting OUTPUT to prevent startup glitch.
  digitalWrite(PUMP_RELAY_PIN, RELAY_OFF);
  pinMode(PUMP_RELAY_PIN, OUTPUT);
  setPumpState(false);

  Serial.begin(9600);
  while (!Serial) {
    ; // Wait for serial port connection if needed
  }

  Serial.println(F("===================================================="));
  Serial.println(F("  Arduino Automatic Irrigation System (AND Logic)"));
  Serial.println(F("===================================================="));
  Serial.print(F("Moisture Threshold : <= "));
  Serial.print(MOISTURE_THRESHOLD);
  Serial.println(F("% (ALL 3 sensors required)"));
  Serial.print(F("Relay Trigger Type : "));
  Serial.println(RELAY_ACTIVE_LOW ? F("Active-LOW") : F("Active-HIGH"));
  Serial.print(F("Mode               : "));
  Serial.println(CALIBRATION_MODE ? F("CALIBRATION (Pump Locked OFF)") : F("AUTOMATIC"));
  Serial.println(F("===================================================="));
}

// ============================================================================
// Main Loop
// ============================================================================
void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastReadTime < READ_INTERVAL_MS) {
    return;
  }
  lastReadTime = currentTime;

  // 1. Read averaged raw values from all three soil moisture sensors
  int raw1 = readAveragedAnalog(SENSOR1_PIN);
  int raw2 = readAveragedAnalog(SENSOR2_PIN);
  int raw3 = readAveragedAnalog(SENSOR3_PIN);

  // 2. Convert raw readings to calibrated moisture percentages (0 - 100%)
  int moisture1 = rawToMoisturePercent(raw1, SENSOR1_DRY, SENSOR1_WET);
  int moisture2 = rawToMoisturePercent(raw2, SENSOR2_DRY, SENSOR2_WET);
  int moisture3 = rawToMoisturePercent(raw3, SENSOR3_DRY, SENSOR3_WET);

  // 3. Apply AND control logic (pump stays OFF in calibration mode)
  if (CALIBRATION_MODE) {
    setPumpState(false);
  } else {
    if (moisture1 <= MOISTURE_THRESHOLD &&
        moisture2 <= MOISTURE_THRESHOLD &&
        moisture3 <= MOISTURE_THRESHOLD) {
      // Turn ON water pump
      setPumpState(true);
    } else {
      // Turn OFF water pump
      setPumpState(false);
    }
  }

  // 4. Print sensor readings and pump status to Serial Monitor
  Serial.print(F("S1: "));
  Serial.print(moisture1);
  Serial.print(F("% (raw "));
  Serial.print(raw1);
  Serial.print(F(") | S2: "));
  Serial.print(moisture2);
  Serial.print(F("% (raw "));
  Serial.print(raw2);
  Serial.print(F(") | S3: "));
  Serial.print(moisture3);
  Serial.print(F("% (raw "));
  Serial.print(raw3);
  Serial.print(F(") | Pump: "));
  Serial.println(pumpRunning ? F("ON") : F("OFF"));
}
