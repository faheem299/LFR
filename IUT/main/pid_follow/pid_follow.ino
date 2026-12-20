/*
 * PID line following.
 * QTR position: 0 (left) → 3500 (centre) → 7000 (right)
 * Error: negative = line left, positive = line right
 */

#define SETPOINT  3500   // centre of 8-sensor array

void followLine()
{
  uint16_t position = qtr.readLineBlack(sensorValues);

  // All-white → lost line
  bool allWhite = true;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    if (sensorValues[i] > 200) { allWhite = false; break; }
  }
  if (allWhite) { recoverLine(); return; }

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
  // Spin toward last known line direction
  (lastError > 0) ? motorDrive(150, -150) : motorDrive(-150, 150);

  uint32_t t = millis();
  while (millis() - t < 1500) {
    qtr.readLineBlack(sensorValues);
    for (uint8_t i = 0; i < NUM_SENSORS; i++) {
      if (sensorValues[i] > 300) return;  // found it
    }
  }
  // Still nothing → give up
  motorStop();
  robotState = IDLE;
  Serial.println(F("Line lost. Stopped."));
}