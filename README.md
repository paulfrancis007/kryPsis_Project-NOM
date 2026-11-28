# Project-NOM — Rover-Mounted Automated Snack Catapult

**BotJungle 2.0 Buildathon Submission — Team kryPsis**

Project-NOM is an Arduino-based mobile snack-delivery robot that mounts an automated, rubber-band-powered catapult onto a differential-drive rover chassis. It combines a 3D-printed dual-servo catapult mechanism with a DC motor rover platform so the system can drive into position and launch lightweight snacks on command.

> Full competition submission details are in [PROJECT_SUBMISSION.md](PROJECT_SUBMISSION.md).

---

## Repository Structure

```text
kryPsis_Project-NOM/
├── README.md
├── PROJECT_SUBMISSION.md
├── src/
│   └── project_nom/
│       └── project_nom.ino            # Integrated rover + catapult Arduino sketch
├── hardware/
│   ├── catapult.stl                   # 3D-printable catapult arm & mount
│   └── circuit diagram.PNG            # Base catapult wiring diagram (Arduino Uno)
├── docs/
│   └── WIRING_AND_ARCHITECTURE.md     # Full rover + catapult pinout & control docs
└── media/
    ├── img 1.webp                     # Electronics components
    ├── img 2.webp                     # 3D-printed catapult parts & hardware
    └── img 3.webp                     # Breadboard & servo test wiring
```

---

## How It Works

1. **Mobility Subsystem (Rover):**  
   A differential-drive rover chassis powered by DC motors through a dual H-bridge driver (e.g., L298N). Controlled via Serial/Bluetooth commands (`F`, `B`, `L`, `R`, `S`, `+`, `-`).
2. **Snack Delivery Subsystem (Catapult):**  
   A 3D-printed catapult arm and bracket ([hardware/catapult.stl](hardware/catapult.stl)) tensioned with a rubber band and actuated by two SG90 micro-servos:
   - **Arm Servo (`D5`):** Moves the catapult arm between load and launch positions.
   - **Lock Servo (`D9`):** Engages and releases the trigger lock.
   - **Pushbutton (`D7`):** Provides a physical manual launch trigger alongside the Serial `X` command.
3. **Safety Interlock:**  
   Whenever a launch is triggered (either via pushbutton or Serial `X`), the firmware automatically stops the rover before releasing the catapult lock.

---

## How to Build & Run

### Hardware Requirements
- Arduino Uno (or compatible)
- 2x SG90 Micro Servos
- Pushbutton + pull-down resistor (10 kΩ) + jumper wires / breadboard
- 3D-printed catapult parts ([hardware/catapult.stl](hardware/catapult.stl)), rubber band, M3/small bolt & nut, paperclip
- Rover chassis with DC drive motors + dual H-bridge motor driver (e.g., L298N)
- Battery pack / 5V power supply

### Setup Steps
1. **3D Print & Assemble Catapult:** Print [hardware/catapult.stl](hardware/catapult.stl) and assemble the arm, pivot bolt/nut, rubber band, and paperclip trigger linkage, then mount the assembly securely onto the rover chassis.
2. **Wire the Circuit:**
   - Wire the catapult servos and pushbutton as shown in [hardware/circuit diagram.PNG](hardware/circuit%20diagram.PNG) (`D5`, `D9`, `D7`).
   - Wire the L298N motor driver to pins `D2`, `D3`, `D4`, `D6`, `D8`, `D11` as documented in [docs/WIRING_AND_ARCHITECTURE.md](docs/WIRING_AND_ARCHITECTURE.md).
3. **Upload the Firmware:**
   - Open [src/project_nom/project_nom.ino](src/project_nom/project_nom.ino) in **Arduino IDE**.
   - Select **Board:** `Arduino Uno` and the appropriate **Port**.
   - Click **Upload**. *(If a Bluetooth module is connected to `D0/D1`, disconnect it during upload.)*
4. **Calibrate & Test:**
   - Open the Arduino Serial Monitor at **9600 baud**.
   - Verify rover movement (`F`, `B`, `L`, `R`, `S`) before loading a rubber band.
   - Adjust `ARM_LOAD_ANGLE`, `ARM_FIRE_ANGLE`, `LOCK_ENGAGE_ANGLE`, and `LOCK_RELEASE_ANGLE` in `project_nom.ino` if needed for your servo horn orientation.
   - Test firing (`X` or physical button) in a clear area with lightweight snacks.

---

## Credits & References

- **Base Catapult Design:** Adapted from [*Automatic Rubber Band Catapult* by CreativeLabs on Instructables](https://www.instructables.com/Automatic-Rubber-Band-Catapult) (3D-printed catapult mechanism, base servo/button wiring concept, and reference build photos in `media/`).
- **Arduino `Servo` Library:** Standard Arduino Servo library for SG90 PWM control.
