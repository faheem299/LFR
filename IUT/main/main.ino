/*
 * ============================================================
 *  LINE FOLLOWING ROBOT — Arduino Nano + QTR-8RC + N20 + HC-SR04
 *  WIRING:
 *    QTR-8RC S0-S7  → D2, D3, D4, D5, D6, D7, D8, D9
 *    L298N ENA(PWM) → D10   IN1 → A0   IN2 → A1
 *    L298N ENB(PWM) → D11   IN3 → A2   IN4 → A3
 *    HC-SR04 TRIG   → D12   ECHO → D13
 *    Push Button    → A4  (INPUT_PULLUP, active LOW)
 *
 *  LIBRARIES: QTRSensors (Pololu), NewPing (Tim Eckel)
 *
 *  BUTTON:  short press (<800ms) = start/stop
 *           long  press (≥800ms) = calibrate
 * ============================================================
 */

#include <QTRSensors.h>
#include <NewPing.h>
#include <EEPROM.h>



#define DEBUG_SENSORS 1 
uint32_t lastDebugPrint = 0;







// ── Motor pins ───────────────────────────────────────────────
#define ENA  10
#define IN1  3
#define IN2  4
#define ENB  11
#define IN3  5
#define IN4  6

// ── QTR-8RC ─────────────────────────────────────────────────
#define NUM_SENSORS 8
const uint8_t sensorPins[NUM_SENSORS] = {A0, A1, A2, A3, A4, A5, A6, A7};
int sensorValues[NUM_SENSORS];
int sensorMin[NUM_SENSORS];
int sensorMax[NUM_SENSORS];

// ── Ultrasonic ───────────────────────────────────────────────
#define TRIG_PIN  12
#define ECHO_PIN  13
#define OBS_DIST  15   // cm — trigger obstacle avoidance

// ── Button ───────────────────────────────────────────────────
#define BTN_PIN   2

// ── PID & speed ──────────────────────────────────────────────
#define BASE_SPEED  255   // cruise speed (0–255)
#define MAX_SPEED   255
#define MIN_SPEED   0

float Kp = 0.08f;
float Ki = 0.0003f;
float Kd = 0.6f;

// ── EEPROM layout ────────────────────────────────────────────
#define EEPROM_CAL_FLAG  0    // 0xAB = calibrated
#define EEPROM_MIN_BASE  1    // 8 × uint16 = 16 bytes
#define EEPROM_MAX_BASE  17   // 8 × uint16 = 16 bytes

// ── Globals ──────────────────────────────────────────────────
QTRSensors  qtr;
NewPing     sonar(TRIG_PIN, ECHO_PIN, 50);
uint16_t    sensorValues[NUM_SENSORS];

float lastError = 0;
float integral  = 0;

enum State { IDLE, FOLLOWING };
State robotState = IDLE;

// ─────────────────────────────────────────────────────────────


void printSensors()
{
  if (millis() - lastDebugPrint < 150) return;
  lastDebugPrint = millis();

  uint16_t position = qtr.readLineBlack(sensorValues);
  Serial.print(F("pos:"));
  Serial.print(position);
  Serial.print(F("  raw: "));
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    Serial.print(sensorValues[i]);
    Serial.print('\t');
  }
  Serial.println();
}





void setup()
{
  Serial.begin(9600);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  motorStop();

  pinMode(BTN_PIN, INPUT_PULLUP);

  qtr.setTypeRC();
  qtr.setSensorPins(sensorPins, NUM_SENSORS);

  if (EEPROM.read(EEPROM_CAL_FLAG) == 0xAB) {
    loadCalibration();
    Serial.println(F("Calibration loaded."));
  } else {
    Serial.println(F("No calibration. Long-press to calibrate."));
  }

  Serial.println(F("Short press = Start | Long press = Calibrate"));
}

// ─────────────────────────────────────────────────────────────
void loop()
{
#if DEBUG_SENSORS
  printSensors();
#endif

  int btn = readButton();

  if (robotState == IDLE) {
    if (btn == 2) {
      runCalibration();
    } else if (btn == 1) {
      integral  = 0;
      lastError = 0;
      robotState = FOLLOWING;
      Serial.println(F("Following..."));
    }
    return;
  }

  if (robotState == FOLLOWING) {
    if (btn > 0) {
      motorStop();
      robotState = IDLE;
      Serial.println(F("Stopped."));
      return;
    }
    unsigned int d = sonar.ping_cm();
    if (d > 0 && d < OBS_DIST) {
      motorStop();
      obstacleAvoid();
      integral  = 0;
      lastError = 0;
    }
    followLine();
  }
}