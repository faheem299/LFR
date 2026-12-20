void line_follow_left()
{
 
  int pos=0;
  int y=0;
  side='l';
  while(1)
  {
        byte r=push(3);
        if(r>0)
        {motor(0,0);
          break;
        }
   reading();
   if(sum>5 && sum<8 && digitalvalue[0]==1 && digitalvalue[7]==1)
   {
    uint32_t timer = millis();
    while ((digitalvalue[7] || digitalvalue[0]) && sum <8) {
      reading();
      if (millis() - timer > i_timer) {
        i_mode = !i_mode;
        digitalWrite(led, i_mode);
        cross = 's'; //to avoid any unnecessary sharp turns
        break;
      }
    }
    flag = 'l'; //specific guided turn for Y section
   }
    if(sum==0)
    {
      Serial.print("flag: ");
      Serial.println(flag);
      if(flag!='s'){
      flag=='l'? (motor(-14*spl, 14*spr)):(motor(14*spl, -14*spr));
      while(digitalvalue[4]!=1 &&digitalvalue[5]!=1&&digitalvalue[6]!=1)reading();
      flag='s';
      }
      else if( flag=='s' && pos>-8 && pos<8)
      {
      //motor(0,0);delay(20);
        m3=millis();
        // code for u turn 
        while(sum==0){
          reading();
        if(millis()-m3 >u_turndelay)
        { 
          side=='l'? (motor(-14*spl, 14*spr)):(motor(14*spl, -14*spr));
           while(digitalvalue[4]!=1 &&digitalvalue[5]!=1 &&digitalvalue[6]!=1)reading();
           pos=0;
           break;
        }
        }
      }
    }
    if (sum == 3 || sum == 2||sum==1) {
      Serial.print("cross: ");
      Serial.println(cross);
      if(cross!='s')
      {
        cross=='l'? (motor(-14*spl, 14*spr)):(motor(14*spl, -14*spr));

        while(digitalvalue[4]+digitalvalue[5]+digitalvalue[6]+digitalvalue[7]>0 )reading();  // it is a crucial loop for maze
         while(digitalvalue[4]==0 &&digitalvalue[5]==0&&digitalvalue[6]==0)reading();
         cross='s';   
      }
      // straight
      if (digitalsum == 0b00011000) {
        if (pos != 0) {
          (pos >0) ? motor(-17 * spl, 17 * spr) : motor(17 * spl, -17 * spr);
          (pos >0) ?delay(pos*6): delay(-pos*6);
          pos = 0;
        }
        motor(23 * spl, 23 * spr);
      }
      // right deviations (line moving right, robot steers right)
      else if (digitalsum == 0b00001000) { motor(23 * spl, 22 * spr); if (pos < 1) pos = 1; }
      else if (digitalsum == 0b00001100) { motor(23 * spl, 20 * spr); if (pos < 2) pos = 2; }
      else if (digitalsum == 0b00000100) { motor(23 * spl, 18 * spr); if (pos < 3) pos = 3; }
      else if (digitalsum == 0b00000110) { motor(23 * spl, 14 * spr); if (pos < 4) pos = 4; }
      else if (digitalsum == 0b00000010) { motor(23 * spl, 10 * spr); if (pos < 5) pos = 5; }
      else if (digitalsum == 0b00000011) { motor(23 * spl,  6 * spr); if (pos < 6) pos = 6; }
      else if (digitalsum == 0b00000001) { motor(23 * spl,  0 * spr); if (pos < 7) pos = 7; }
      // left deviations
      else if (digitalsum == 0b00110000) { motor(22 * spl, 23 * spr); if (pos > -1) pos = -1; }
      else if (digitalsum == 0b01110000) { motor(20 * spl, 23 * spr); if (pos > -2) pos = -2; }
      else if (digitalsum == 0b01100000) { motor(18 * spl, 23 * spr); if (pos > -3) pos = -3; }
      else if (digitalsum == 0b11100000) { motor(14 * spl, 23 * spr); if (pos > -4) pos = -4; }
      else if (digitalsum == 0b11000000) { motor(10 * spl, 23 * spr); if (pos > -5) pos = -5; }
      else if (digitalsum == 0b10000000) { motor( 6 * spl, 23 * spr); if (pos > -6) pos = -6; }
    }
    
    else if(sum == 5 || sum == 4)
    {
      // right junction: outer left sensors active, center active
      // sensors 11,10 → 7,6  |  sensors 0,1 stay same
      if (digitalvalue[7] == 1 && digitalvalue[6] == 1 && digitalvalue[0] == 0
          && digitalvalue[1] == 0 && digitalvalue[4] + digitalvalue[3] > 0)
      {
        flag = 'r';
        if (side == 'r') {
          while (digitalvalue[7] == 1 && digitalvalue[0] == 0) reading();
          if (digitalvalue[0] == 0) {
            delay(turn_delay);
            reading();
            if (sum != 0) cross = 'r';
          }
        }
      }

      else if (digitalvalue[0] == 1 && digitalvalue[1] == 1 && digitalvalue[7] == 0
               && digitalvalue[6] == 0 && digitalvalue[4] + digitalvalue[3] > 0)
      {
        flag = 'l';
        if (side == 'l') {
          while (digitalvalue[7] == 0 && digitalvalue[0] == 1) reading();
          if (digitalvalue[7] == 0) {  // 11→7
            delay(turn_delay);
            reading();
            if (sum != 0) cross = 'l';
          }
        }
      }
      m1 = millis();
    }
    m2 = millis();
    if (m2 - m1 > 500) flag = 's';
    else if (sum == 8)  // 12→8 full coverage
    {
      delay(100);
      reading();
      if (sum == 8) {  // 12→8
        motor(0, 0);
        while (sum == 8) reading();  // 12→8
        delay(1000);
      }
      else if (sum != 0) cross = 's';
      else if (sum == 0) { flag = side; m1 = millis(); }
    }
  }
}

