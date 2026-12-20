/*
 * QTR-8RC calibration — spins robot over line ~4 seconds.
 * Saves min/max to EEPROM. Loads on boot automatically.
 */

void runCalibration()
{
  Serial.println(F("Calibrating... move robot over the line."));

  uint32_t start = millis();
  bool dir = true;

  while (millis() - start < 4000) {
    if ((millis() - start) % 500 < 10) dir = !dir;
    dir ? motorDrive(130, -130) : motorDrive(-130, 130);
    qtr.calibrate();
    delay(5);
  }
  motorStop();
  saveCalibration();
  Serial.println(F("Done. Calibration saved to EEPROM."));
}

void saveCalibration()
{
  uint16_t addr = EEPROM_MIN_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.put(addr, qtr.calibrationOn.minimum[i]); addr += 2;
  }
  addr = EEPROM_MAX_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.put(addr, qtr.calibrationOn.maximum[i]); addr += 2;
  }
  EEPROM.write(EEPROM_CAL_FLAG, 0xAB);
}

void loadCalibration()
{
  qtr.calibrationOn.minimum = new uint16_t[NUM_SENSORS];
  qtr.calibrationOn.maximum = new uint16_t[NUM_SENSORS];

  uint16_t addr = EEPROM_MIN_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.get(addr, qtr.calibrationOn.minimum[i]); addr += 2;
  }
  addr = EEPROM_MAX_BASE;
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    EEPROM.get(addr, qtr.calibrationOn.maximum[i]); addr += 2;
  }
}