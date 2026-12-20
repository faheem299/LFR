#include <EEPROM.h>
#include <NewPing.h>

// ---- sonar ----
#define TRIGGER_PIN   15
#define ECHO_PIN      17
#define TRIGGER_PINl  19
#define ECHO_PINl     23
#define TRIGGER_PINr  11
#define ECHO_PINr     13
#define MAX_DISTANCE  50

NewPing sonarf(TRIGGER_PIN,  ECHO_PIN,  MAX_DISTANCE);
NewPing sonarl(TRIGGER_PINl, ECHO_PINl, MAX_DISTANCE);
NewPing sonarr(TRIGGER_PINr, ECHO_PINr, MAX_DISTANCE);

unsigned long tf, tr, tl;
int sf, sl, sr;
int obstacle_limit = 15;
int wall_limit     = 20;

// ---- motors ----
#define ENB 52
#define IN3 50
#define IN4 48
#define ENA 46
#define IN2 44
#define IN1 42

// ---- tuning ----
#define spl          5
#define spr          5
#define u_turndelay  100
#define turn_delay   30
#define turn90_delay 180
#define i_timer      150
#define led          13

// ---- timing ----
uint32_t m1, m2, m3;

// ---- state ----
char cross  = 's';
char flag   = 's';
char side   = 'l';
bool i_mode = 1;

//const int sensorPin[8] = {22, 24, 26, 28, 30, 32, 34, 36};
const int sensorPin = 22;  // single sensor pin
const int sw    = A0;

// ---- sensor arrays ----
int     analogvalue[8];
int     digitalvalue[8];
uint8_t digitalsum;
int     sum;

int maximum[8] = {0,   0,   0,   0,   0,   0,   0,   0  };
int minimum[8] = {1023,1023,1023,1023,1023,1023,1023,1023};
int mid[8]     = {500, 500, 500, 500, 500, 500, 500, 500 };

void setup()
{
  Serial.begin(9600);

  pinMode(IN1,   OUTPUT);
  pinMode(IN2,   OUTPUT);
  pinMode(IN3,   OUTPUT);
  pinMode(IN4,   OUTPUT);
  pinMode(ENA,   OUTPUT);
  pinMode(ENB,   OUTPUT);
// for (int i = 0; i < 8; i++) {
//   pinMode(sensorPin[i], INPUT);
// }

pinMode(sensorPin, INPUT); 
  pinMode(sw,    INPUT_PULLUP);
  pinMode(led,   OUTPUT);

  // load calibration from EEPROM
  for (int i = 0; i < 8; i++)
  {
    int val = EEPROM.read(i) * 4;
    if (val > 0) mid[i] = val;        // keep 500 default if never calibrated
    maximum[i] = EEPROM.read(i + 8)  * 4;
    minimum[i] = EEPROM.read(i + 16) * 4;
    Serial.print("Sensor "); Serial.print(i);
    Serial.print(" mid:"); Serial.println(mid[i]);
  }

  tf = tr = tl = millis();
  Serial.println("Ready. Short press=start  Long press=calibrate");
}

void loop()
{
  byte r = push(sw);

  if (r == 1)       // short press → start robot
  {
    side = 'l';
    line_follow_obstacle();
  }
  else if (r == 2)  // long press → calibrate
  {
    calibration();
    Serial.println("Calibration done.");
  }
}