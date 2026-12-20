void reading()
{
  //sum = 0;
  //digitalsum = 0;

  //for (int i = 0; i < 8; i++)
  //{
    // read directly from pin - no MUX needed
  //  digitalvalue[i] = digitalRead(sensorPin[i]) ^ i_mode;
  //}

 // digitalsum = (uint8_t)(
  //  digitalvalue[7] * 128 +
  //  digitalvalue[6] * 64  +
  //  digitalvalue[5] * 32  +
  //  digitalvalue[4] * 16  +
  //  digitalvalue[3] * 8   +
  //  digitalvalue[2] * 4   +
  //  digitalvalue[1] * 2   +
  //  digitalvalue[0] * 1
  //);

  //for (int i = 0; i < 8; i++)
  //  sum += digitalvalue[i];

    sum = 0;
  digitalsum = 0;

  // single sensor read
  
  sum = 0;
  digitalsum = 0;
  digitalvalue[0] = digitalRead(sensorPin) ^ i_mode;
  sum = digitalvalue[0];
  digitalsum = (uint8_t)digitalvalue[0];

}
void show_value()
{
  reading();
  // Display the digital values in a single row with spacing
  for (int i = 0; i < 8; i++) {

    
    // Print to Serial as well
    Serial.print(digitalvalue[i]);
    Serial.print(" ");
  }

  // Print to Serial for debugging
  Serial.print(String(digitalsum, 10) + " "); // Converting binary to decimal
  Serial.print(sum);
  Serial.println();
  
  // Add a delay to allow for visual checking of values
  delay(500);

}