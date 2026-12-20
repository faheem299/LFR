bool sonar_readf(bool mode) {
  if (tf - millis() > 50 || mode) {
    tf = millis();
    sf = sonarf.ping_cm();
    if (sf <= 2) sf = 50;
  }
  if (sf < obstacle_limit) return 1;
  else return 0;
}
bool sonar_readr(bool mode) {
  if (tr - millis() > 50 || mode) {
    tr = millis();
    sr= sonarr.ping_cm();
    if (sr <= 2) sr = 50;
  }
  if (sr < obstacle_limit) return 1;
  else return 0;
}
bool sonar_readl(bool mode) {
  if (tl - millis() > 50 || mode) {
    tl = millis();
    sl= sonarl.ping_cm();
    if (sl <= 2) sl = 50;
  }
  if (sl < obstacle_limit) return 1;
  else return 0;
}

