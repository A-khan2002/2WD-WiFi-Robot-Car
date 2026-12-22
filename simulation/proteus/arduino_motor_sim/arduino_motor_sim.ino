/*
 * Proteus-Compatible Arduino Uno Motor Driver Simulation Sketch
 * Project: 2WD-WiFi-Robot-Car (Stage A: Motor Control Verification)
 *
 * NOTE: Proteus cannot natively simulate ESP32 Wi-Fi/WebSocket stacks.
 * Use this sketch on an Arduino Uno (ATmega328P) model with an L298N or
 * L293D H-bridge + two DC motors + Virtual Terminal (9600 baud).
 *
 * Serial Commands (send via Virtual Terminal, newline terminated):
 *   F      -> Forward
 *   B      -> Reverse
 *   L      -> Spin Left
 *   R      -> Spin Right
 *   S      -> Stop
 *   E      -> Emergency Stop (latched)
 *   X      -> Reset E-Stop
 *   V0..9  -> Speed preset (10%..100%)
 */

const uint8_t PIN_ENA = 5;   // PWM Left Motor
const uint8_t PIN_IN1 = 7;
const uint8_t PIN_IN2 = 8;

const uint8_t PIN_ENB = 6;   // PWM Right Motor
const uint8_t PIN_IN3 = 9;
const uint8_t PIN_IN4 = 10;

const bool INVERT_LEFT  = false;
const bool INVERT_RIGHT = false;

uint8_t currentPwm = 160;    // ~63% default
bool estopLatched  = false;

void driveMotor(uint8_t in1, uint8_t in2, uint8_t enPin, int speedPwm, bool invert) {
    if (invert) speedPwm = -speedPwm;
    if (speedPwm == 0) {
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);
        analogWrite(enPin, 0);
    } else if (speedPwm > 0) {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
        analogWrite(enPin, constrain(speedPwm, 0, 255));
    } else {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
        analogWrite(enPin, constrain(-speedPwm, 0, 255));
    }
}

void stopAll() {
    driveMotor(PIN_IN1, PIN_IN2, PIN_ENA, 0, INVERT_LEFT);
    driveMotor(PIN_IN3, PIN_IN4, PIN_ENB, 0, INVERT_RIGHT);
}

void setup() {
    pinMode(PIN_ENA, OUTPUT);
    pinMode(PIN_IN1, OUTPUT);
    pinMode(PIN_IN2, OUTPUT);
    pinMode(PIN_ENB, OUTPUT);
    pinMode(PIN_IN3, OUTPUT);
    pinMode(PIN_IN4, OUTPUT);

    stopAll();
    Serial.begin(9600);
    Serial.println(F("2WD Motor Sim Ready [F/B/L/R/S/E/X/V0..9]"));
}

void loop() {
    if (!Serial.available()) return;
    char ch = toupper(Serial.read());

    if (ch == 'E') {
        estopLatched = true;
        stopAll();
        Serial.println(F("STATE=ESTOP"));
        return;
    }
    if (ch == 'X') {
        estopLatched = false;
        stopAll();
        Serial.println(F("STATE=STOPPED (ESTOP CLEARED)"));
        return;
    }
    if (ch == 'V' && Serial.available()) {
        int digit = Serial.read() - '0';
        if (digit >= 0 && digit <= 9) {
            currentPwm = (uint8_t)map(digit, 0, 9, 40, 255);
            Serial.print(F("PWM="));
            Serial.println(currentPwm);
        }
        return;
    }
    if (estopLatched) {
        stopAll();
        Serial.println(F("BLOCKED: ESTOP ACTIVE"));
        return;
    }

    switch (ch) {
        case 'F':
            driveMotor(PIN_IN1, PIN_IN2, PIN_ENA, currentPwm, INVERT_LEFT);
            driveMotor(PIN_IN3, PIN_IN4, PIN_ENB, currentPwm, INVERT_RIGHT);
            Serial.println(F("STATE=FORWARD"));
            break;
        case 'B':
            driveMotor(PIN_IN1, PIN_IN2, PIN_ENA, -currentPwm, INVERT_LEFT);
            driveMotor(PIN_IN3, PIN_IN4, PIN_ENB, -currentPwm, INVERT_RIGHT);
            Serial.println(F("STATE=REVERSE"));
            break;
        case 'L':
            driveMotor(PIN_IN1, PIN_IN2, PIN_ENA, -currentPwm, INVERT_LEFT);
            driveMotor(PIN_IN3, PIN_IN4, PIN_ENB, currentPwm, INVERT_RIGHT);
            Serial.println(F("STATE=LEFT"));
            break;
        case 'R':
            driveMotor(PIN_IN1, PIN_IN2, PIN_ENA, currentPwm, INVERT_LEFT);
            driveMotor(PIN_IN3, PIN_IN4, PIN_ENB, -currentPwm, INVERT_RIGHT);
            Serial.println(F("STATE=RIGHT"));
            break;
        case 'S':
            stopAll();
            Serial.println(F("STATE=STOPPED"));
            break;
        default:
            break;
    }
}
