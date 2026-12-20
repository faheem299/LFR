/*
 * Push button — INPUT_PULLUP, active LOW.
 * Returns: 0 = nothing, 1 = short press, 2 = long press (≥800ms)
 */

#define DEBOUNCE_MS   30
#define LONG_PRESS_MS 800

int readButton()
{
  if (digitalRead(BTN_PIN) != LOW) return 0;
  delay(DEBOUNCE_MS);
  if (digitalRead(BTN_PIN) != LOW) return 0;

  uint32_t t = millis();
  while (digitalRead(BTN_PIN) == LOW) {}  // wait for release

  return (millis() - t >= LONG_PRESS_MS) ? 2 : 1;
}