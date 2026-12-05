Arduino Automatic Irrigation System
Irrigation Control Logic – AND Condition

Develop an automatic irrigation system using:

Arduino Uno
3 Capacitive Soil Moisture Sensors V1.2
3-Channel 12V Relay Module
1 Single 12V DC Water Pump
Main Requirement

The irrigation system must use AND logic for all three soil moisture sensors.

PUMP ON CONDITION:

Turn ON the single 12V water pump ONLY IF all three sensors simultaneously detect soil moisture levels of 40% or below.

cpp
if (moisture1 <= 40 &&
    moisture2 <= 40 &&
    moisture3 <= 40) {
    // Turn ON water pump
}
else {
    // Turn OFF water pump
}

Pump Operation
Continuously monitor all three moisture sensors.
Convert analog readings into calibrated moisture percentages.
Check whether Sensor 1, Sensor 2, and Sensor 3 are all at or below 40%.
If ALL conditions are TRUE, activate the pump through Relay Channel 1.
If ANY sensor is above 40%, deactivate the pump.
Repeat the monitoring process continuously.
Pin Configuration
Sensor 1: A0
Sensor 2: A1
Sensor 3: A2
Pump Relay: D7
Additional Requirements
Use a single water pump.
Use only one relay channel for pump control.
Set the moisture threshold to 40% for all sensors.
Display all sensor readings and pump status in the Serial Monitor.
Include sensor calibration.
Account for active-LOW or active-HIGH relay modules.
Generate complete Arduino code and a circuit wiring diagram.

Expected Result: The pump must never activate unless all three soil moisture sensors simultaneously read 40% or below.