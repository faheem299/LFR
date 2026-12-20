/*
 * HC-SR04 obstacle avoidance — U-shape bypass.
 * Tune TURN90_MS on your actual robot first.
 */

#define OBS_SPD       160
#define TURN90_MS     340   // ← TUNE THIS (ms for 90° turn at OBS_SPD)
#define BYPASS_FWD_MS 320   // forward to clear obstacle side
#define PARALLEL_MS   500   // forward alongside obstacle

void obstacleAvoid()
{
  Serial.println(F("Obstacle! Bypassing..."));
  motorStop(); delay(100);

  // Right 90°
  turnRight(OBS_SPD); delay(TURN90_MS); motorStop(); delay(200);
  // Forward past obstacle
  moveForward(OBS_SPD); delay(BYPASS_FWD_MS); motorStop(); delay(200);
  // Left 90°
  turnLeft(OBS_SPD); delay(TURN90_MS); motorStop(); delay(200);
  // Forward alongside obstacle
  moveForward(OBS_SPD); delay(PARALLEL_MS); motorStop(); delay(200);
  // Left 90°
  turnLeft(OBS_SPD); delay(TURN90_MS); motorStop(); delay(200);

  // Forward until line reappears (centre sensors)
  moveForward(OBS_SPD);
  uint32_t t = millis();
  while (millis() - t < 2000) {
    readSensorsRaw();
    if (getCalibratedValue(3) > LINE_THRESHOLD || getCalibratedValue(4) > LINE_THRESHOLD) break;
  }
  motorStop(); delay(80);

  // Right 90° to realign with line direction
  turnRight(OBS_SPD); delay(TURN90_MS); motorStop(); delay(80);

  Serial.println(F("Bypass done."));
}