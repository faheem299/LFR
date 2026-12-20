/*
 * HC-SR04 obstacle avoidance — U-shape bypass.
 * Tune TURN90_MS on your actual robot first.
 */

#define OBS_SPD       160
#define TURN90_MS     340   // ← TUNE THIS (ms for 90° turn at OBS_SPD)
#define BYPASS_FWD_MS 320   // forward to clear obstacle side
#define PARALLEL_MS   500   // forward alongside obstacle

void obsTurnRight(int spd, int ms) { motorDrive(spd, -spd); delay(ms); motorStop(); delay(80); }
void obsTurnLeft(int spd, int ms)  { motorDrive(-spd, spd); delay(ms); motorStop(); delay(80); }

void obstacleAvoid()
{
  Serial.println(F("Obstacle! Bypassing..."));
  motorStop(); delay(100);

  obsTurnRight(OBS_SPD, TURN90_MS);
  moveForward(OBS_SPD); delay(BYPASS_FWD_MS); motorStop(); delay(80);
  obsTurnLeft(OBS_SPD, TURN90_MS);
  moveForward(OBS_SPD); delay(PARALLEL_MS); motorStop(); delay(80);
  obsTurnLeft(OBS_SPD, TURN90_MS);

  moveForward(OBS_SPD);
  uint32_t t = millis();
  while (millis() - t < 2000) {
    if (getPositionAuto() >= 0) break;   // line reacquired
  }
  motorStop(); delay(80);

  obsTurnRight(OBS_SPD, TURN90_MS);

  Serial.println(F("Bypass done."));
}