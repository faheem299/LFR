const int sensorPin = 7; // your only connected channel (D6)

void setup() {
  Serial.begin(9600);
}

unsigned long readSensor(int pin) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, HIGH);
  delayMicroseconds(10); // charge the capacitor

  pinMode(pin, INPUT); // switch to input, no pull-up
  unsigned long startTime = micros();

  while (digitalRead(pin) == HIGH) {
    if (micros() - startTime > 3000) break; // timeout safety
  }

  return micros() - startTime; // time to discharge = reading
}

void loop() {
  unsigned long value = readSensor(sensorPin);
  Serial.print("Discharge time (us): ");
  Serial.println(value);
  delay(200);
}