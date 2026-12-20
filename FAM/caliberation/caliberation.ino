void calibration()
{
  Serial.println("Calibrating...");

  // reset arrays first
  for (int i = 0; i < 8; i++) {
    maximum[i] = 0;
    minimum[i] = 1023;
  }

  motor(100, -100);  // spin in place
  for (int i = 0; i < 5000; i++) {
    // read sensors directly - NOT calling reading()
    // because reading() uses mid[] which isn't ready yet
    for (int j = 0; j < 8; j++) {
      digitalWrite(s0, j & 0x01);
      digitalWrite(s1, j & 0x02);
      digitalWrite(s2, j & 0x04);
      analogvalue[j] = analogRead(input);
      maximum[j] = max(maximum[j], analogvalue[j]);
      minimum[j] = min(minimum[j], analogvalue[j]);
    }
  }
  motor(0, 0);

  for (int i = 0; i < 8; i++) {        // 12 → 8
    mid[i] = (maximum[i] + minimum[i]) / 2;
    EEPROM.write(i,      mid[i] / 4);     delay(10);
    EEPROM.write(i + 8,  maximum[i] / 4); delay(10);  // i+12 → i+8
    EEPROM.write(i + 16, minimum[i] / 4); delay(10);  // i+24 → i+16

    Serial.print("Sensor "); Serial.print(i);
    Serial.print(" min:"); Serial.print(minimum[i]);
    Serial.print(" max:"); Serial.print(maximum[i]);
    Serial.print(" mid:"); Serial.println(mid[i]);
  }
  Serial.println("Calibration Done.");
}