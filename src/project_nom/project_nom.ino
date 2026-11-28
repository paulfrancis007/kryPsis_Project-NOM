/*
 * Project-NOM: Rover-Mounted Automatic Rubber Band Catapult
 * Team: kryPsis (BotJungle 2.0 Buildathon)
 *
 * Description:
 *   Integrates a 2-channel DC motor rover chassis (via L298N or compatible
 *   dual H-bridge motor driver) with an automated two-servo rubber-band
 *   catapult mechanism.
 *
 *   Base catapult wiring & concept adapted from:
 *   "Automatic Rubber Band Catapult" by CreativeLabs (Instructables)
 *   https://www.instructables.com/Automatic-Rubber-Band-Catapult
 *
 * Pin Mapping (Arduino Uno):
 *   Catapult Subsystem (matches hardware/circuit diagram.PNG):
 *     - Pin 5  : Catapult Arm Servo (SG90)
 *     - Pin 9  : Lock / Trigger Servo (SG90)
 *     - Pin 7  : Manual Fire Pushbutton (active HIGH with external pull-down)
 *
 *   Rover Mobility Subsystem (L298N Dual H-Bridge):
 *     - Pin 3  : ENA (Left Motors PWM - Timer2, avoids Servo Timer1 conflict)
 *     - Pin 2  : IN1 (Left Motors Direction A)
 *     - Pin 4  : IN2 (Left Motors Direction B)
 *     - Pin 11 : ENB (Right Motors PWM - Timer2, avoids Servo Timer1 conflict)
 *     - Pin 6  : IN3 (Right Motors Direction A)
 *     - Pin 8  : IN4 (Right Motors Direction B)
 *
 *   Status:
 *     - Pin 13 : Built-in LED (ON when catapult is armed)
 *
 * Serial / Bluetooth Commands (9600 baud):
 *   F : Move Forward       B : Move Backward
 *   L : Turn Left          R : Turn Right
 *   S : Stop Rover         A : Arm / Reset Catapult
 *   X : Fire Catapult      + / - : Adjust Rover Speed
 *   ? : Print Command Help
 */

#include <Servo.h>

// --- Catapult Pin Definitions ---
const int CATAPULT_SERVO_PIN = 5;
const int LOCK_SERVO_PIN     = 9;
const int BUTTON_PIN         = 7;

// --- Rover Motor Driver Pin Definitions (L298N) ---
const int ENA_PIN = 3;   // PWM (Timer2)
const int IN1_PIN = 2;
const int IN2_PIN = 4;

const int ENB_PIN = 11;  // PWM (Timer2)
const int IN3_PIN = 6;
const int IN4_PIN = 8;

const int STATUS_LED_PIN = 13;

// --- Servo Angle Calibration ---
// Adjust these angles to match your physical servo horn mounting.
const int ARM_LOAD_ANGLE   = 0;    // Arm pulled back / ready to lock
const int ARM_FIRE_ANGLE   = 180;  // Arm swung forward to launch
const int LOCK_ENGAGE_ANGLE  = 90; // Lock holding the arm
const int LOCK_RELEASE_ANGLE = 0;  // Lock open to fire

// --- Timing & Debounce Constants ---
const unsigned long DEBOUNCE_DELAY_MS = 50;
const unsigned long FIRE_SETTLE_MS    = 500;
const unsigned long RESET_DELAY_MS    = 1000;

// --- Rover Speed Settings (0 - 255) ---
const int SPEED_STEP = 25;
const int MIN_SPEED  = 100;
const int MAX_SPEED  = 255;

Servo catapultServo;
Servo lockServo;

int roverSpeed = 180;
bool isArmed = false;

// Button debounce state
int lastButtonReading = LOW;
int stableButtonState = LOW;
unsigned long lastDebounceTime = 0;

void setup() {
  Serial.begin(9600);

  // Catapult I/O
  pinMode(BUTTON_PIN, INPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);

  catapultServo.attach(CATAPULT_SERVO_PIN);
  lockServo.attach(LOCK_SERVO_PIN);

  // Rover Motor Driver I/O
  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(ENB_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT);
  pinMode(IN4_PIN, OUTPUT);

  stopRover();
  armCatapult();

  Serial.println(F("Project-NOM initialized."));
  printHelp();
}

void loop() {
  handleSerialCommands();
  handlePushbutton();
}

// ============================================================================
// Serial / Bluetooth Command Handler
// ============================================================================

void handleSerialCommands() {
  if (Serial.available() <= 0) {
    return;
  }

  char cmd = (char)Serial.read();

  // Ignore newline / carriage return characters
  if (cmd == '\n' || cmd == '\r') {
    return;
  }

  switch (cmd) {
    case 'F':
    case 'f':
      moveForward();
      Serial.println(F("Rover: Forward"));
      break;

    case 'B':
    case 'b':
      moveBackward();
      Serial.println(F("Rover: Backward"));
      break;

    case 'L':
    case 'l':
      turnLeft();
      Serial.println(F("Rover: Left"));
      break;

    case 'R':
    case 'r':
      turnRight();
      Serial.println(F("Rover: Right"));
      break;

    case 'S':
    case 's':
      stopRover();
      Serial.println(F("Rover: Stopped"));
      break;

    case 'A':
    case 'a':
      armCatapult();
      break;

    case 'X':
    case 'x':
      fireCatapult();
      break;

    case '+':
      roverSpeed = min(MAX_SPEED, roverSpeed + SPEED_STEP);
      Serial.print(F("Speed: "));
      Serial.println(roverSpeed);
      break;

    case '-':
      roverSpeed = max(MIN_SPEED, roverSpeed - SPEED_STEP);
      Serial.print(F("Speed: "));
      Serial.println(roverSpeed);
      break;

    case '?':
      printHelp();
      break;

    default:
      break;
  }
}

void printHelp() {
  Serial.println(F("--- Project-NOM Commands ---"));
  Serial.println(F("F/B/L/R : Move Forward/Backward/Left/Right"));
  Serial.println(F("S       : Stop Rover"));
  Serial.println(F("A       : Arm / Reset Catapult"));
  Serial.println(F("X       : Fire Catapult (stops rover first)"));
  Serial.println(F("+ / -   : Adjust Rover Speed"));
}

// ============================================================================
// Pushbutton Handler (with debounce)
// ============================================================================

void handlePushbutton() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS) {
    if (reading != stableButtonState) {
      stableButtonState = reading;
      if (stableButtonState == HIGH) {
        Serial.println(F("Manual trigger pressed."));
        fireCatapult();
      }
    }
  }

  lastButtonReading = reading;
}

// ============================================================================
// Catapult Control Functions
// ============================================================================

void armCatapult() {
  Serial.println(F("Catapult: Arming..."));
  catapultServo.write(ARM_LOAD_ANGLE);
  delay(FIRE_SETTLE_MS);
  lockServo.write(LOCK_ENGAGE_ANGLE);
  delay(FIRE_SETTLE_MS);

  isArmed = true;
  digitalWrite(STATUS_LED_PIN, HIGH);
  Serial.println(F("Catapult: Armed and ready."));
}

void fireCatapult() {
  // Safety interlock: halt rover before launching
  stopRover();

  Serial.println(F("Catapult: Firing!"));
  isArmed = false;
  digitalWrite(STATUS_LED_PIN, LOW);

  lockServo.write(LOCK_RELEASE_ANGLE);
  delay(FIRE_SETTLE_MS);
  catapultServo.write(ARM_FIRE_ANGLE);
  delay(RESET_DELAY_MS);

  armCatapult();
}

// ============================================================================
// Rover Mobility Functions (Differential Drive)
// ============================================================================

void setMotors(bool leftFwd, bool leftRev, bool rightFwd, bool rightRev, int speed) {
  digitalWrite(IN1_PIN, leftFwd ? HIGH : LOW);
  digitalWrite(IN2_PIN, leftRev ? HIGH : LOW);
  analogWrite(ENA_PIN, (leftFwd || leftRev) ? speed : 0);

  digitalWrite(IN3_PIN, rightFwd ? HIGH : LOW);
  digitalWrite(IN4_PIN, rightRev ? HIGH : LOW);
  analogWrite(ENB_PIN, (rightFwd || rightRev) ? speed : 0);
}

void moveForward() {
  setMotors(true, false, true, false, roverSpeed);
}

void moveBackward() {
  setMotors(false, true, false, true, roverSpeed);
}

void turnLeft() {
  setMotors(false, true, true, false, roverSpeed);
}

void turnRight() {
  setMotors(true, false, false, true, roverSpeed);
}

void stopRover() {
  setMotors(false, false, false, false, 0);
}
