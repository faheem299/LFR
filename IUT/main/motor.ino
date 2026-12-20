/*
 * Motor control — L298N with Arduino Nano.
 * left / right: -255 to +255 (negative = reverse)
 */

void motorDrive(int left, int right)
{
  // LEFT
  if (left >= 0) {
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    analogWrite(ENA, constrain(left, 0, 255));
  } else {
    digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
    analogWrite(ENA, constrain(-left, 0, 255));
  }
  // RIGHT
  if (right >= 0) {
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
    analogWrite(ENB, constrain(right, 0, 255));
  } else {
    digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
    analogWrite(ENB, constrain(-right, 0, 255));
  }
}

void motorStop()
{
  analogWrite(ENA, 0); analogWrite(ENB, 0);
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void turnLeft(int s)    { motorDrive(-s,  s); }
void turnRight(int s)   { motorDrive( s, -s); }
void moveForward(int s) { motorDrive( s,  s); }