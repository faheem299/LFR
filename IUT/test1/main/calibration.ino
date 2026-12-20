/*
 * TCRT-8 analog calibration — spins robot over line ~4 seconds,
 * recording min/max raw analogRead() per sensor.
 * Saves to EEPROM, loads on boot automatically.
 */

void runCalibration()
{
  Serial.println(F("Calibrating... move robot over the line."));

  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    sensorMin[i] = 1023;
    sensorMax[i] = 0;
  }

  uint32_t start = millis();
  bool dir = true;

  while (millis() - start < 4000) {
    if ((millis() - start) % 500 < 10) dir = !dir;
    dir ? motorDrive(130, -130) : motorDrive(-130, 130);

    readSensorsRaw();
    for (uint8_t i = 0; i < NUM_SENSORS; i++) {
      if (sensorValues[i] < sensorMin[i]) sensorMin[i] = sensorValues[i];
      if (sensorValues[i] > sensorMax[i]) sensorMax[i] = sensorValues[i];
    }
    delay(5);
  }
  motorStop();
  saveCalibration();
  // Serial.println(F("Done. Calibration saved to EEPROM."));
}

void saveCalibration()
{
  uint16_t addr = EEPROM_MIN_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.put(addr, sensorMin[i]); addr += 2;
  }
  addr = EEPROM_MAX_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.put(addr, sensorMax[i]); addr += 2;
  }
  EEPROM.write(EEPROM_CAL_FLAG, 0xAB);
}

void loadCalibration()
{
  uint16_t addr = EEPROM_MIN_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.get(addr, sensorMin[i]); addr += 2;
  }
  addr = EEPROM_MAX_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.get(addr, sensorMax[i]); addr += 2;
  }
}