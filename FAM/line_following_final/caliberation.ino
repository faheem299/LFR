// void calibration()
// {
//   Serial.println("=== Sensor Check ===");
//   Serial.println("Place robot on WHITE surface first");
//   Serial.println("Press button to continue...");
  
//   // wait for button press
//   while(push(sw) == 0);
//   delay(500);

//   // read white surface values
//   Serial.println("Reading WHITE surface...");
//   for (int i = 0; i < 8; i++) {
//     Serial.print("Sensor "); Serial.print(i);
//     Serial.print(" (pin "); Serial.print(sensorPin[i]);
//     Serial.print(") = "); Serial.println(digitalRead(sensorPin[i]));
//   }
void calibration()
{
  Serial.println("=== Single Sensor Check ===");
  Serial.println("Place sensor on WHITE surface");
  Serial.println("Press button to continue...");
  while (push(sw) == 0);
  delay(500);

  int white = digitalRead(sensorPin);
  Serial.print("WHITE = ");
  Serial.println(white);

  Serial.println("Place sensor ON BLACK LINE");
  Serial.println("Press button to continue...");
  while (push(sw) == 0);
  delay(500);

  int black = digitalRead(sensorPin);
  Serial.print("BLACK = ");
  Serial.println(black);

  if (white == 1 && black == 0) {
    i_mode = 0;
    Serial.println("i_mode = 0 (normal)");
  }
  else if (white == 0 && black == 1) {
    i_mode = 1;
    Serial.println("i_mode = 1 (inverted)");
  }
  else {
    Serial.println("WARNING: sensor not reading correctly");
    Serial.println("Check wiring and IR LED glow");
  }

  Serial.println("=== Live Test ===");
  Serial.println("Move sensor across line");
  Serial.println("Press button to stop...");
  while (push(sw) == 0)
  {
    reading();
    Serial.print("Sensor = ");
    Serial.print(digitalvalue[0]);
    Serial.print(" | ");
    Serial.println(digitalvalue[0] == 1 ? "ON LINE" : "OFF LINE");
    delay(200);
  }
  Serial.println("Calibration Done.");


  delay(1000);
  Serial.println("Now place robot ON THE BLACK LINE");
  Serial.println("Press button to continue...");

  // wait for button press
  while(push(sw) == 0);
  delay(500);

  // read black line values
  Serial.println("Reading BLACK LINE...");
  for (int i = 0; i < 8; i++) {
    Serial.print("Sensor "); Serial.print(i);
    Serial.print(" (pin "); Serial.print(sensorPin);
    Serial.print(") = "); Serial.println(digitalRead(sensorPin));
  }

  delay(1000);

  // check i_mode
  Serial.println("=== Checking i_mode ===");
  Serial.println("Place center sensors ON THE LINE");
  Serial.println("Press button to continue...");
  while(push(sw) == 0);
  delay(500);

  reading();
  Serial.print("sum = "); Serial.println(sum);
  Serial.print("digitalsum = "); Serial.println(digitalsum, BIN);

  if (sum == 0) {
    // no sensors active — probably inverted
    i_mode = 1;
    reading();  // re-read with new i_mode
    Serial.println("i_mode set to 1 (inverted)");
  } else {
    i_mode = 0;
    Serial.println("i_mode set to 0 (normal)");
  }

  // final check - live reading
  Serial.println("=== Live Sensor Test ===");
  Serial.println("Move robot across line slowly");
  Serial.println("Press button to stop test...");

  while (push(sw) == 0)
  {
    reading();
    for (int i = 0; i < 8; i++) {
      Serial.print(digitalvalue[i]);
      Serial.print(" ");
    }
    Serial.print("| sum: "); Serial.print(sum);
    Serial.print(" | bits: "); Serial.println(digitalsum, BIN);
    delay(200);
  }

  Serial.println("=== Calibration Done ===");
  Serial.println("If sensors look wrong:");
  Serial.println("  1. Adjust potentiometers on IR module");
  Serial.println("  2. Check wiring order matches sensorPin[]");
  Serial.println("  3. Change i_mode in main file");
}