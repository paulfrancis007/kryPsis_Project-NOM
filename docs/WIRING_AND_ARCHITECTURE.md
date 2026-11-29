# Wiring & System Architecture — Project-NOM

This document details the hardware architecture, pin mapping, and control protocol for **Project-NOM** (rover-mounted automated rubber-band catapult).

---

## 1. System Architecture

Project-NOM combines two subsystems on a single **Arduino Uno** controller:

1. **Snack Delivery Subsystem (Catapult):** Based on the *Automatic Rubber Band Catapult* design, using two SG90 micro-servos (arm/launch + lock/trigger) and a manual pushbutton.
2. **Mobility Subsystem (Rover):** A differential-drive rover chassis driven by DC motors through a dual H-bridge motor driver (e.g., L298N).

```mermaid
flowchart LR
    PWR["Battery / USB 5V Power"] --> UNO["Arduino Uno"]
    PWR --> L298N["L298N Dual H-Bridge"]
    CTRL["Serial Monitor / HC-05 Bluetooth (RX/TX)"] --> UNO
    BTN["Pushbutton (Pin 7)"] --> UNO

    UNO -->|"Pin 5 (PWM)"| S1["Catapult Arm Servo (SG90)"]
    UNO -->|"Pin 9 (PWM)"| S2["Lock / Trigger Servo (SG90)"]

    UNO -->|"Pins 2, 3 (ENA), 4"| L298N
    UNO -->|"Pins 6, 8, 11 (ENB)"| L298N
    L298N --> ML["Left DC Motor(s)"]
    L298N --> MR["Right DC Motor(s)"]
```

---

## 2. Pinout Table (Arduino Uno)

### Catapult Subsystem
Matches [hardware/circuit diagram.PNG](../hardware/circuit%20diagram.PNG):

| Component | Signal / Role | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| Catapult Arm Servo (SG90) | PWM Signal | `D5` | Pulls/swings the catapult arm |
| Lock / Trigger Servo (SG90) | PWM Signal | `D9` | Engages/releases the trigger lock |
| Fire Pushbutton | Digital Input | `D7` | Active `HIGH` with pull-down resistor to `GND` |
| Status LED | Digital Output | `D13` | On-board LED (`HIGH` when armed) |

### Rover Mobility Subsystem (L298N Motor Driver)

| L298N Pin | Role | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| `ENA` | Left Motor Speed (PWM) | `D3` | Uses Timer2 PWM (avoids `Servo.h` Timer1 conflict) |
| `IN1` | Left Motor Direction A | `D2` | Digital output |
| `IN2` | Left Motor Direction B | `D4` | Digital output |
| `ENB` | Right Motor Speed (PWM) | `D11` | Uses Timer2 PWM (avoids `Servo.h` Timer1 conflict) |
| `IN3` | Right Motor Direction A | `D6` | Digital output |
| `IN4` | Right Motor Direction B | `D8` | Digital output |

> **Why `D3` and `D11` for `ENA`/`ENB`?**  
> On the Arduino Uno, the standard `Servo` library uses **Timer1**, which disables `analogWrite()` PWM output on pins `D9` and `D10`. Assigning `ENA` to `D3` and `ENB` to `D11` (both on **Timer2**) ensures smooth rover speed control alongside the two catapult servos.

---

## 3. Power Notes

- **Common Ground:** Ensure the Arduino `GND`, L298N `GND`, external battery `GND`, and servo `GND` are all connected together.
- **Motor & Servo Current:** DC drive motors should be powered from the external battery pack via the L298N `12V`/`VMS` input rather than the Arduino `5V` pin. If servos jitter under load, supply them from a dedicated 5V regulator/USB rail sharing a common ground with the Arduino.

---

## 4. Control Protocol (9600 Baud)

Commands can be sent over USB Serial Monitor or an optional Bluetooth module (such as HC-05) wired to `D0 (RX)` / `D1 (TX)` (disconnect RX/TX while uploading sketches):

| Command | Action |
| :--- | :--- |
| `F` | Move rover forward |
| `B` | Move rover backward |
| `L` | Turn rover left (in-place differential turn) |
| `R` | Turn rover right (in-place differential turn) |
| `S` | Stop rover |
| `A` | Arm / reset catapult |
| `X` | Fire catapult (automatically stops rover first) |
| `+` / `-` | Increase / decrease rover speed (`100`–`255`) |
| `?` | Print command help over Serial |
