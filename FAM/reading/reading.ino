void reading()
{
  sum=0;
  for(int i=0;i<8; i++)
  {
    digitalWrite(s0,i & 0x01);
    digitalWrite(s1,i & 0x02);
    digitalWrite(s2,i & 0x04);
    analogvalue[i]= analogRead(input);
    (analogvalue[i]>mid[i]) ? digitalvalue[i]=1 ^ i_mode: digitalvalue[i]=0 ^ i_mode;
  }
  digitalsum= 128 *digitalvalue[7]+ 64 *digitalvalue[6]+ 32 *digitalvalue[5]+ 16 *digitalvalue[4]+ 8 *digitalvalue[3]+ 4 *digitalvalue[2] + 2*digitalvalue[1]+ 1*digitalvalue[0];
  sum= digitalvalue[0]+ digitalvalue[1]+digitalvalue[2]+ digitalvalue[3]+ digitalvalue[4]+ digitalvalue[5]+ digitalvalue[6]+ digitalvalue[7];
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