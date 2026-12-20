/*
 * PID line following using TCRT-8 analog array with Maze Solving.
 * Position: 0 (left) → 3500 (centre) → 7000 (right)
 * Assumes HIGHER raw analog = darker/line (flip in getCalibratedValue if reversed).
 */
int sensorDigital[NUM_SENSORS];
int sumOnSensor, sensorWeight;
String direction = "straight";
#define TURN_SPEED 130
#define TURN_TIMEOUT 1500
#define CENTER_IDX_LOW  3
#define CENTER_IDX_HIGH 4
#define SETPOINT     3500
#define LINE_THRESHOLD 300   // calibrated 0-1000 value considered "on the line"

int getCalibratedValue(uint8_t i)
{
  int raw = sensorValues[i];                   // [cite: 44]
  int range = sensorMax[i] - sensorMin[i];     // [cite: 45]
  if (range < 5) return 0;                     // [cite: 45]

  int val = (long)(raw - sensorMin[i]) * 1000 / range; // [cite: 46]
  return constrain(val, 0, 1000);              // [cite: 47]
}

void followLine()
{
  readSensorsRaw();                            // [cite: 48]

  // ── 1. CHECK FOR INTERSECTIONS / DEAD ENDS FIRST ──
  bool left_seen  = (getCalibratedValue(0) > LINE_THRESHOLD) || (getCalibratedValue(1) > LINE_THRESHOLD);
  bool right_seen = (getCalibratedValue(6) > LINE_THRESHOLD) || (getCalibratedValue(7) > LINE_THRESHOLD);
  
  bool straight_seen = false;
  for (uint8_t i = 2; i <= 5; i++) {
    if (getCalibratedValue(i) > LINE_THRESHOLD) straight_seen = true;
  }

  // Handle Dead End
  if (!left_seen && !right_seen && !straight_seen) {
    motorDrive(0, 0); 
    turnRight(150);   // Turn 180 degrees 
    while (getCalibratedValue(3) < LINE_THRESHOLD && getCalibratedValue(4) < LINE_THRESHOLD) {
      readSensorsRaw();
    }
    logTurn('B');     // Record the backtrack
    return;
  }

  // Handle Intersections (Using Left-Hand-On-Wall rule as example)
  if (left_seen || right_seen) {
    motorDrive(BASE_SPEED, BASE_SPEED); delay(50); // Move forward slightly to center axles
    readSensorsRaw();
    
    if (left_seen) {
      turnLeft(130); delay(200);
      while(getCalibratedValue(2) < LINE_THRESHOLD) { readSensorsRaw(); }
      logTurn('L');
      return;
    } else if (straight_seen) {
      logTurn('S');   // Went straight through a right-turn option
      // Let PID handle going straight, don't return
    } else {
      turnRight(130); delay(200);
      while(getCalibratedValue(5) < LINE_THRESHOLD) { readSensorsRaw(); }
      logTurn('R');
      return;
    }
  }

  // ── 2. STANDARD PID LINE FOLLOWING ──
  // If no intersection was handled, proceed with normal line following
  int weights[NUM_SENSORS] = {0, 1000, 2000, 3000, 4000, 5000, 6000, 7000}; // [cite: 48]
  long weightedSum = 0;                        // [cite: 48]
  long total = 0;                              // [cite: 49]
  bool onLine = false;                         // [cite: 49]

  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    int cal = getCalibratedValue(i);           // [cite: 49]
    if (cal > LINE_THRESHOLD) onLine = true;   // [cite: 50]
    weightedSum += (long)cal * weights[i];     // [cite: 50]
    total += cal;                              // [cite: 50]
  }

  if (!onLine) { recoverLine(); return; }      // [cite: 51]

  int position = weightedSum / total;          // [cite: 51]

  float error      = (float)position - SETPOINT; // [cite: 52]
  integral        += error;                    // [cite: 53]
  integral         = constrain(integral, -5000.0f, 5000.0f); // [cite: 54]
  float derivative = error - lastError;        // [cite: 54]
  lastError        = error;                    // [cite: 55]
  
  float correction = Kp * error + Ki * integral + Kd * derivative; // [cite: 56]
  int leftSpeed  = constrain((int)(BASE_SPEED + correction), MIN_SPEED, MAX_SPEED); // [cite: 57]
  int rightSpeed = constrain((int)(BASE_SPEED - correction), MIN_SPEED, MAX_SPEED); // [cite: 57]

  motorDrive(leftSpeed, rightSpeed);           // [cite: 57]
}

void recoverLine()
{
  (lastError > 0) ? motorDrive(150, -150) : motorDrive(-150, 150); // [cite: 58]

  uint32_t t = millis();                       // [cite: 58]
  while (millis() - t < 1500) {                // [cite: 59]
    readSensorsRaw();                          // [cite: 59]
    for (uint8_t i = 0; i < NUM_SENSORS; i++) { // [cite: 60]
      if (getCalibratedValue(i) > LINE_THRESHOLD) return; // [cite: 60]
    }
  }
  motorStop();                                 // [cite: 61]
  robotState = IDLE;                           // [cite: 61]
  Serial.println(F("Line lost. Stopped."));    // [cite: 61]
}