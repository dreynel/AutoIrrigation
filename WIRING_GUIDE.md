# Wiring Guide — Arduino Automatic Irrigation System

This guide explains how to wire the **Arduino Uno**, **3 Capacitive Soil Moisture Sensors V1.2**, **3-Channel 12V Relay Module** (using Channel 1 only), and **12V DC Water Pump**.

---

## Components Required

| Component | Quantity | Notes |
| --- | :---: | --- |
| Arduino Uno | 1 | Powered via USB (5V) or DC barrel jack (7–12V) |
| Capacitive Soil Moisture Sensor V1.2 | 3 | 3.3V–5V compatible; analog output (`AOUT`) |
| 3-Channel 12V Relay Module | 1 | Only **Channel 1** is used; Channels 2 & 3 remain unconnected |
| 12V DC Water Pump | 1 | Single pump controlled by Relay Channel 1 |
| 12V DC Power Supply | 1 | Rated at least **2A** (or higher than pump stall current + relay coil current) |
| 1N4007 Diode *(recommended)* | 1 | Flyback diode across pump terminals to suppress voltage spikes |
| Breadboard & Jumper Wires | As needed | Use thicker wire (18–20 AWG) for the 12V pump circuit |

---

## Circuit Wiring Diagram

```text
                       +5V ------------------------------------+-------------------+-------------------+
                                                               |                   |                   |
                                                              VCC                 VCC                 VCC
                                                      +----------------+  +----------------+  +----------------+
                                                      |   Sensor 1     |  |   Sensor 2     |  |   Sensor 3     |
                                                      | Capacitive V1.2|  | Capacitive V1.2|  | Capacitive V1.2|
                                                      +----------------+  +----------------+  +----------------+
                                                        | AOUT     | GND    | AOUT     | GND    | AOUT     | GND
                                                        |          |        |          |        |          |
+-----------------------+                               |          |        |          |        |          |
|      ARDUINO UNO      |                               |          |        |          |        |          |
|                       |                               |          |        |          |        |          |
|                   A0  |<------------------------------+          |        |          |        |          |
|                   A1  |<-----------------------------------------+--------+          |        |          |
|                   A2  |<-----------------------------------------+-------------------+--------+          |
|                       |                                          |                   |                   |
|                  GND  |---+--------------------------------------+-------------------+-------------------+
|                       |   |
|                   D7  |---+---------------------------+
+-----------------------+   |                           |
                            | (Common Ground)           |
                            v                           v
                 +-----------------------------------------------+
                 |        3-CHANNEL 12V RELAY MODULE             |
                 |                                               |
                 |  Control Side:                                |
                 |   DC+ (12V) <--- 12V Power Supply (+)         |
                 |   DC- (GND) <--- 12V Power Supply (-) & Uno GND
                 |   IN1       <--- Arduino D7  (Active Channel) |
                 |   IN2       ---- (Not Connected)              |
                 |   IN3       ---- (Not Connected)              |
                 |                                               |
                 |  Relay Channel 1 Output (Dry Contacts):       |
                 |   [NC]  (Not Connected)                       |
                 |   [COM] <--- 12V Power Supply (+)             |
                 |   [NO]  ---> 12V Water Pump (+)               |
                 +-----------------------------------------------+
                                         |
                                         | (From NO)
                                         v
                                    +---------+
                           +------->|  12V    |
                           |        |  WATER  |
                     1N4007 Diode   |  PUMP   |
                  (Stripe/Cathode   +---------+
                      at Pump +)         |
                           |             | (Pump -)
                           +-------------+-------> 12V Power Supply (-)
```

---

## Pin-by-Pin Wiring Tables

### 1. Capacitive Soil Moisture Sensors V1.2 → Arduino Uno

| Sensor | Sensor Pin | Arduino Uno Pin | Notes |
| --- | --- | --- | --- |
| **Sensor 1** | `VCC` | `5V` | Shared 5V rail (via breadboard) |
| **Sensor 1** | `GND` | `GND` | Shared GND rail |
| **Sensor 1** | `AOUT` / `AUOT` | `A0` | Analog moisture signal |
| **Sensor 2** | `VCC` | `5V` | Shared 5V rail |
| **Sensor 2** | `GND` | `GND` | Shared GND rail |
| **Sensor 2** | `AOUT` / `AUOT` | `A1` | Analog moisture signal |
| **Sensor 3** | `VCC` | `5V` | Shared 5V rail |
| **Sensor 3** | `GND` | `GND` | Shared GND rail |
| **Sensor 3** | `AOUT` / `AUOT` | `A2` | Analog moisture signal |

### 2. 3-Channel 12V Relay Module (Control Side)

| Relay Module Pin | Connect To | Notes |
| --- | --- | --- |
| `DC+` / `VCC` | **12V Power Supply (+)** | Required to power the 12V relay coils (do **not** connect to Arduino 5V) |
| `DC-` / `GND` | **12V Power Supply (-)** AND **Arduino `GND`** | Common ground is required for the `D7` control signal |
| `IN1` | **Arduino `D7`** | Controls Relay Channel 1 (water pump) |
| `IN2` | *Unconnected* | Unused channel |
| `IN3` | *Unconnected* | Unused channel |

> **Note on Trigger Jumper (if your module has one):**
> Some 12V relay modules have a `H/L` (High/Low) trigger selector jumper per channel.
> - Set the jumper on Channel 1 to **`L`** if using `RELAY_ACTIVE_LOW = true` (default in the sketch).
> - Set the jumper on Channel 1 to **`H`** if using `RELAY_ACTIVE_LOW = false`.

### 3. Relay Channel 1 Output → 12V Water Pump (Load Side)

| From | To | Notes |
| --- | --- | --- |
| **12V Power Supply (+)** | Relay Channel 1 **`COM`** | Common terminal of the relay switch |
| Relay Channel 1 **`NO`** (Normally Open) | **12V Water Pump (+)** | Pump receives power only when Relay 1 is energized |
| **12V Water Pump (-)** | **12V Power Supply (-)** | Return path to the 12V power supply |
| Relay Channel 1 **`NC`** (Normally Closed) | *Unconnected* | Keep disconnected so the pump stays OFF when unpowered |
| **1N4007 Flyback Diode** *(recommended)* | Across Pump `(+)` and `(-)` | **Cathode (silver stripe)** to Pump `(+)` and **Anode** to Pump `(-)` |

---

## Important Electrical & Safety Notes

1. **Do NOT power the 12V relay coils or 12V pump from the Arduino `5V` pin.**
   The Arduino Uno's 5V regulator cannot supply 12V or high motor current. Always use an external 12V DC power supply for both the 12V relay module coils (`DC+`/`DC-`) and the 12V water pump.
2. **Common Ground (`GND`) is essential.**
   Connect the Arduino Uno `GND` to the relay module `DC-` / `GND` (which also connects to the 12V supply `-`) so the `D7` signal has a shared reference voltage.
3. **Use Normally Open (`NO`) + Common (`COM`).**
   Wiring the pump to `NO` guarantees the pump defaults to **OFF** if the Arduino resets, loses power, or is disconnected.
4. **Prevent Inductive Reset Glitches.**
   DC water pumps generate back-EMF spikes when switching off. Adding a **1N4007 diode** in reverse bias across the pump terminals (stripe on `+`) protects the relay contacts and prevents the Arduino from resetting.
5. **Protect the Capacitive Soil Moisture Sensors.**
   Only insert the sensor probe up to the **white line** printed on the PCB. Never submerge the top electronics or connector in water.
6. **Powering the Arduino Uno.**
   You can power the Arduino via USB (for Serial Monitor monitoring) or via the DC barrel jack (7–12V). If you share the 12V power supply with the Arduino barrel jack and notice resets when the pump starts, power the Arduino from a separate 5V USB adapter or add a 470µF–1000µF electrolytic capacitor across the 12V supply rails.

---

## Pre-Power-On Checklist

- [ ] Sensor 1 → `A0`, Sensor 2 → `A1`, Sensor 3 → `A2`.
- [ ] Relay `IN1` → `D7`; `IN2` and `IN3` are left disconnected.
- [ ] Relay `DC+` / `DC-` connected to the 12V supply (not Arduino 5V).
- [ ] Arduino `GND` tied to relay `GND` / 12V supply `(-)`.
- [ ] Pump wired through Relay Channel 1 **`COM`** and **`NO`** (not `NC`).
- [ ] `RELAY_ACTIVE_LOW` in `AutoIrrigation.ino` matches your relay module type.
- [ ] Water pump is submerged/primed before testing (do not run a submersible pump dry).
