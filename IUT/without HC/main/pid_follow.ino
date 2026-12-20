/*
 * PID line following using TCRT-8 analog array.
 * Position: 0 (left) → 3500 (centre) → 7000 (right)
 * Assumes HIGHER raw analog = darker/line (flip in getCalibratedValue if reversed).
 */

#define SETPOINT     3500
#define LINE_THRESHOLD 300   // calibrated 0-1000 value considered "on the line"

int getCalibratedValue(uint8_t i)
{
  int raw = sensorValues[i];
  int range = sensorMax[i] - sensorMin[i];
  if (range < 5) return 0;  // avoid divide-by-zero on a dead/uncalibrated sensor

  int val = (long)(raw - sensorMin[i]) * 1000 / range;
  return constrain(val, 0, 1000);
  // If your board reads LOWER raw value on black instead of higher,
  // change to: return constrain(1000 - val, 0, 1000);
}

void followLine()
{
  readSensorsRaw();

  int weights[NUM_SENSORS] = {0, 1000, 2000, 3000, 4000, 5000, 6000, 7000};
  long weightedSum = 0;
  long total = 0;
  bool onLine = false;

  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    int cal = getCalibratedValue(i);
    if (cal > LINE_THRESHOLD) onLine = true;
    weightedSum += (long)cal * weights[i];
    total += cal;
  }

  if (!onLine) { recoverLine(); return; }

  int position = weightedSum / total;

  // ── PID ──────────────────────────────────────────────────
  float error      = (float)position - SETPOINT;
  integral        += error;
  integral         = constrain(integral, -5000.0f, 5000.0f);
  float derivative = error - lastError;
  lastError        = error;

  float correction = Kp * error + Ki * integral + Kd * derivative;

  int leftSpeed  = constrain((int)(BASE_SPEED + correction), MIN_SPEED, MAX_SPEED);
  int rightSpeed = constrain((int)(BASE_SPEED - correction), MIN_SPEED, MAX_SPEED);

  motorDrive(leftSpeed, rightSpeed);
}

void recoverLine()
{
  (lastError > 0) ? motorDrive(150, -150) : motorDrive(-150, 150);

  uint32_t t = millis();
  while (millis() - t < 1500) {
    readSensorsRaw();
    for (uint8_t i = 0; i < NUM_SENSORS; i++) {
      if (getCalibratedValue(i) > LINE_THRESHOLD) return;  // found it
    }
  }
  motorStop();
  robotState = IDLE;
  Serial.println(F("Line lost. Stopped."));
}