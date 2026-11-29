# Project Submission

## 1. Team details

- **Team name:** kryPsis
- **Team leader:** Paul Francis
- **Team members:** Jonathan George
- **College / institution:** Mar Athanasius College of Engineering
- **Contact email or phone (team leader):** paulfrancis.8e@gamil.com

## 2. Project overview

- **Project title:** Project-NOM
- **Problem statement:** 
Humanity has spent centuries developing increasingly sophisticated food delivery systems, yet somehow, the final few centimetres between a snack and someone's mouth remain tragically dependent on human effort. We decided this was an unacceptable technological bottleneck.
- **Proposed solution:**
A rover-mounted automated food-launching mechanism designed to deliver small snacks through a controlled mechanical launch system. Because apparently, walking up to someone and handing them a biscuit was too conventional. The system combines a mobile rover platform with an automated catapult mechanism, bringing together robotics, mechanical engineering, and questionable snack-delivery logistics.
- **Who benefits from this project?**
Anyone who is hungry, lazy, curious, or simply willing to become a test subject for the future of unnecessarily complicated food delivery. Also, anyone who enjoys watching engineering take a completely unnecessary but entertaining direction.

## 3. Technical details

- **Hardware / components used:**
  - Rover chassis, wheels, and DC drive motors
  - Dual H-bridge motor driver module (L298N-compatible)
  - 3D-printed catapult arm and mounting bracket (`hardware/catapult.stl`)
  - Rubber band, pivot bolt & nut, and paperclip trigger linkage
  - Pushbutton with 10 kΩ pull-down resistor, breadboard, and jumper wires
  - Battery / 5V USB power supply system
  - Lightweight food items for controlled demonstrations
- **Software / programming languages / frameworks used:**
  - Arduino IDE
  - Embedded C / C++ (`src/project_nom/project_nom.ino`)
  - Standard Arduino `Servo.h` library
- **Sensors, boards, or modules used:**
  - Arduino Uno microcontroller board
  - 2x TowerPro SG90 Micro Servos (catapult arm on `D5`, lock/trigger on `D9`)
  - Pushbutton trigger input (`D7`)
  - L298N dual H-bridge motor driver (`D2`, `D3`, `D4`, `D6`, `D8`, `D11`)
- **Communication protocols / connectivity (if any):**
  - Wired PWM and digital GPIO control between the Arduino Uno, L298N motor driver, servos, and pushbutton
  - UART Serial (`9600` baud via USB or optional HC-05 Bluetooth module on `D0`/`D1`) for rover driving (`F`, `B`, `L`, `R`, `S`), speed adjustment (`+`/`-`), arming (`A`), and firing (`X`)

## 4. Implementation

The project integrates a mobile differential-drive rover platform with an automated rubber-band catapult mechanism under a single Arduino Uno controller (`src/project_nom/project_nom.ino`).

The system is divided into two primary subsystems:
- **Mobility subsystem (Rover):** Differential-drive DC motors controlled through an L298N dual H-bridge driver. Speed control uses Timer2 PWM pins (`D3` for `ENA`, `D11` for `ENB`) specifically so it does not conflict with `Servo.h`, which uses Timer1 on the Arduino Uno.
- **Snack delivery subsystem (Catapult):** A 3D-printed catapult arm and U-bracket (`hardware/catapult.stl`) tensioned with a rubber band and actuated by two SG90 servos—one to arm/swing the catapult (`D5`) and one to engage/release the trigger lock (`D9`). Launching can be triggered either by the physical debounced pushbutton (`D7`) or via the Serial `X` command.

**Integration & Safety Interlock:** Whenever a launch is triggered, the firmware automatically halts the rover (`stopRover()`) before releasing the lock servo, then re-arms the mechanism after a short delay. Full pinout and architecture diagrams are documented in [docs/WIRING_AND_ARCHITECTURE.md](docs/WIRING_AND_ARCHITECTURE.md).

## 5. Setup and usage

### Requirements
- Arduino Uno and USB cable
- Assembled rover chassis with DC motors and L298N motor driver
- 3D-printed catapult assembly (`hardware/catapult.stl`), 2x SG90 servos, rubber band, bolt/nut, paperclip, and pushbutton circuit
- Battery / 5V power supply
- Arduino IDE
- Lightweight snacks suitable for controlled testing

### Setup and testing
1. Print `hardware/catapult.stl`, assemble the catapult arm, rubber band, and servo linkage, and mount it securely on the rover chassis.
2. Wire the catapult servos and pushbutton as shown in [hardware/circuit diagram.PNG](hardware/circuit%20diagram.PNG) (`D5`, `D9`, `D7`).
3. Wire the L298N motor driver to the Arduino Uno (`D2`, `D3`, `D4`, `D6`, `D8`, `D11`) following [docs/WIRING_AND_ARCHITECTURE.md](docs/WIRING_AND_ARCHITECTURE.md), ensuring a common ground across all power rails.
4. Open `src/project_nom/project_nom.ino` in Arduino IDE, select **Arduino Uno**, and upload the sketch.
5. Open the Serial Monitor at `9600` baud and test rover movement (`F`, `B`, `L`, `R`, `S`) independently without the rubber band loaded.
6. Calibrate the servo angles (`ARM_LOAD_ANGLE`, `ARM_FIRE_ANGLE`, `LOCK_ENGAGE_ANGLE`, `LOCK_RELEASE_ANGLE`) if needed for your physical servo horn alignment, then test the catapult in a clear area.
7. Integrate both subsystems and conduct demonstrations using lightweight snacks under controlled conditions.

## 6. Demo

- **Demo video link (if available):** *(Add link once recorded/uploaded)*
- **Photos / screenshots:** Included in `media/`:
  - [media/img 1.webp](media/img%201.webp) — Arduino Uno, SG90 servos, pushbutton, resistor, breadboard, and jumper wires
  - [media/img 2.webp](media/img%202.webp) — 3D-printed catapult arm & bracket, rubber band, nut, bolt, and paperclip
  - [media/img 3.webp](media/img%203.webp) — Breadboard and dual-servo test wiring
- **Circuit diagram / CAD / block diagram:** Included in `hardware/` and `docs/`:
  - [hardware/circuit diagram.PNG](hardware/circuit%20diagram.PNG) — Base catapult Arduino Uno wiring diagram
  - [hardware/catapult.stl](hardware/catapult.stl) — 3D-printable catapult STL model
  - [docs/WIRING_AND_ARCHITECTURE.md](docs/WIRING_AND_ARCHITECTURE.md) — Integrated rover + catapult block diagram and pinout

## 7. Challenges and future improvements

- **Challenges faced:**
  - **Timer/PWM conflict on Arduino Uno:** The Arduino `Servo` library uses Timer1, which disables `analogWrite()` PWM on pins `D9` and `D10`.
  - **Mechanical alignment & release consistency:** SG90 servo horn angles and paperclip lock geometry require careful calibration so the arm releases cleanly without binding.
  - **Power & stability on a mobile base:** Sharing power between DC drive motors and servos can cause voltage drops, and catapult recoil requires sturdy mounting on the rover chassis.
- **How you addressed them:**
  - Assigned the rover motor driver PWM pins (`ENA`, `ENB`) to Timer2 pins `D3` and `D11` in `src/project_nom/project_nom.ino`, avoiding any Timer1 conflict with the catapult servos on `D5` and `D9`.
  - Parameterized all servo angles as constants at the top of the sketch for easy mechanical calibration, and added a software safety interlock that stops the rover before firing.
- **What would you improve next?**
  - Add wireless control via a dedicated mobile app or RC receiver (e.g., HC-05 Bluetooth or NRF24L01) instead of tethered USB Serial.
  - Add an ultrasonic sensor to estimate target distance and adjust launch angle/tension automatically.
  - Add a dedicated pan-tilt base for aiming the catapult without rotating the entire rover.

## 8. Credits and references

- **Base Catapult Project:** [*Automatic Rubber Band Catapult* by CreativeLabs on Instructables](https://www.instructables.com/Automatic-Rubber-Band-Catapult) — inspiration and base design for the 3D-printed catapult (`hardware/catapult.stl`), base dual-servo/pushbutton circuit (`hardware/circuit diagram.PNG`), and component/assembly reference photos (`media/`).
- **Libraries:** Standard Arduino `Servo` library (`Servo.h`).
- **Competition Template:** [BotJungle 2.0 Buildathon Submissions](https://github.com/Mrsmarter105/botjungle-buildathon-submissions).

## 9. Declaration

We confirm that the submitted integration, rover add-on code, and documentation are our team's work, and that all third-party designs, photos, and resources (including the base Instructables catapult project) are appropriately credited above.

- **Team leader name:** Paul Francis
- **Date:** 29/11/2026
