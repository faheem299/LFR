/*
 * PID line following using TCRT-8 analog array with auto-polarity detection.
 * Position: 0 (left) → 3500 (centre) → 7000 (right)
 */
int lostCount = 0;
#define LOST_CONFIRM 4
#define SETPOINT 3500

// ── Auto line-follow tuning ──────────────────────────────────
#define DEVIATION_MIN   100   // how far (0-1000 scale) a sensor must be from the mean to count as "high"/"low"
#define ACTIVE_MARGIN   100   // how far above the mean an "active" sensor must read to count as on-line
#define TURN_SPEED      130
#define TURN_TIMEOUT    1500
#define CENTER_IDX_LOW  3
#define CENTER_IDX_HIGH 4

const int weights[NUM_SENSORS] = {0, 1000, 2000, 3000, 4000, 5000, 6000, 7000};

int sensorDigital[NUM_SENSORS];
int sumOnSensor, sensorWeight;
String direction = "straight";

int8_t   polarityLocked   = 0;   // 0 = not yet determined, 1 = line reads high, -1 = line reads low
int      disagreeCount    = 0;
uint32_t recoverStartTime = 0;

// Normalizes a sensor's raw reading to 0-1000 using calibration min/max.
// Returns 500 (neutral) for an uncalibrated/dead sensor so it doesn't skew the mean.
int calibratedNeutral(uint8_t i)
{
  int raw   = sensorValues[i];
  int range = sensorMax[i] - sensorMin[i];
  if (range < 5) return 500;

  int val = (long)(raw - sensorMin[i]) * 1000 / range;
  return constrain(val, 0, 1000);
}

int getPositionAuto()
{
  readSensorsRaw();
  sumOnSensor = 0; sensorWeight = 0;
  int cal[NUM_SENSORS];
  long sum = 0;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) { cal[i] = calibratedNeutral(i); sum += cal[i]; }
  int mean = sum / NUM_SENSORS;
  int highCount = 0, lowCount = 0;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    int d = cal[i] - mean;
    if (d > DEVIATION_MIN) highCount++;
    else if (-d > DEVIATION_MIN) lowCount++;
  }
  int8_t candidate;
  if (highCount > 0 && lowCount == 0) candidate = 1;
  else if (lowCount > 0 && highCount == 0) candidate = -1;
  else if (highCount > 0 && lowCount > 0) candidate = (highCount <= lowCount) ? 1 : -1;
  else candidate = 0;
  if (candidate != 0) {
    if (polarityLocked == 0) { polarityLocked = candidate; disagreeCount = 0; }
    else if (candidate != polarityLocked) { if (++disagreeCount >= 5) { polarityLocked = candidate; disagreeCount = 0; } }
    else disagreeCount = 0;
  }
  if (polarityLocked == 0) return -1;
  bool lineIsHigh = (polarityLocked == 1);
  long weightedSum = 0, total = 0;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    int active = lineIsHigh ? (cal[i] - mean) : (mean - cal[i]);
    sensorDigital[i] = (active > ACTIVE_MARGIN) ? 1 : 0;
    if (sensorDigital[i]) {
      int intensity = lineIsHigh ? cal[i] : (1000 - cal[i]);
      weightedSum += (long)intensity * weights[i];
      total += intensity;
      sumOnSensor++;
    }
  }
  sensorWeight = weightedSum;
  if (total == 0) return -1;
  return weightedSum / total;
}

void updateLeanDirection() {
  int leftSum = sensorDigital[0] + sensorDigital[1] + sensorDigital[2] + sensorDigital[3];
  int rightSum = sensorDigital[4] + sensorDigital[5] + sensorDigital[6] + sensorDigital[7];
  if (leftSum >= 3 && rightSum <= 1) direction = "left";
  else if (rightSum >= 3 && leftSum <= 1) direction = "right";
}

void turnRight(int spd) {
  uint32_t t = millis();
  while (sensorDigital[CENTER_IDX_LOW] != 1 && sensorDigital[CENTER_IDX_HIGH] != 1) {
    motorDrive(spd, -spd);
    getPositionAuto();
    direction = "straight";
    if (millis() - t > TURN_TIMEOUT) break;
  }
  integral = 0; lastError = 0;
}

void turnLeft(int spd) {
  uint32_t t = millis();
  while (sensorDigital[CENTER_IDX_LOW] != 1 && sensorDigital[CENTER_IDX_HIGH] != 1) {
    motorDrive(-spd, spd);
    getPositionAuto();
    direction = "straight";
    if (millis() - t > TURN_TIMEOUT) break;
  }
  integral = 0; lastError = 0;
}

void followLine()
{
  int position = getPositionAuto();
  if (robotState == RECOVERING) {
    if (position >= 0) { robotState = FOLLOWING; integral = 0; lastError = 0; return; }
    if (millis() - recoverStartTime >= 1500) { motorStop(); robotState = IDLE; Serial.println(F("Line lost. Stopped.")); }
    return;
  }
  if (position < 0) {
    lostCount++;
    if (lostCount < LOST_CONFIRM) return;  // ignore brief noise, keep last motor state
    if (direction != "straight") {
      if (direction == "right") turnRight(TURN_SPEED);
      else turnLeft(TURN_SPEED);
      direction = "straight";
      return;
    }
    robotState = RECOVERING;
    recoverStartTime = millis();
    (lastError > 0) ? motorDrive(150, -150) : motorDrive(-150, 150);
    return;
  }
  updateLeanDirection();
  float error      = (float)position - SETPOINT;
  integral        += error;
  integral         = constrain(integral, -5000.0f, 5000.0f);
  float derivative = error - lastError;
  lastError        = error;
  float correction = Kp * error + Ki * integral + Kd * derivative;
  int leftSpeed  = constrain((int)(BASE_SPEED + correction), MIN_SPEED, MAX_SPEED);
  int rightSpeed = constrain((int)(BASE_SPEED - correction), MIN_SPEED, MAX_SPEED);
  motorDrive(leftSpeed, rightSpeed);
  lostCount = 0;
}