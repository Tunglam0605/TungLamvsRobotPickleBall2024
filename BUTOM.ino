/*
  Xử lý nút bấm tay cầm PS2.
*/

void Butom()
  {
    // D-pad UP: tăng tốc lô bắn trên.
    if (ps2x.ButtonPressed(PSB_PAD_UP))
      {
      Serial.println("Nhấn nút PAD_UP");
      if (Speed_Shooting_Top < 235) Speed_Shooting_Top += 25;
      if (Speed_Shooting_Top > 255) Speed_Shooting_Top = 255;
      }

    // D-pad DOWN: giảm tốc lô bắn trên.
    if (ps2x.ButtonPressed(PSB_PAD_DOWN))
      {
      Serial.println("Nhấn nút PAD_DOWN");
      if (Speed_Shooting_Top > 25) Speed_Shooting_Top -= 25;
      if (Speed_Shooting_Top < 0)  Speed_Shooting_Top = 0;
      }

    // D-pad LEFT: giảm tốc lô bắn dưới.
    if (ps2x.ButtonPressed(PSB_PAD_LEFT))
      {
      Serial.println("Nhấn nút PAD_LEFT");
      if (Speed_Shooting_Below > 10) Speed_Shooting_Below -= 5;
      if (Speed_Shooting_Below < 0)  Speed_Shooting_Below = 0;
      }

    // D-pad RIGHT: tăng tốc lô bắn dưới.
    if (ps2x.ButtonPressed(PSB_PAD_RIGHT))
      {
      Serial.println("Nhấn nút PAD_RIGHT");
      if (Speed_Shooting_Below < 245) Speed_Shooting_Below += 5;
      if (Speed_Shooting_Below > 255) Speed_Shooting_Below = 255;
      }

    // L1: đổi mode tốc độ di chuyển và xoay.
    if (ps2x.ButtonPressed(PSB_L1))
      {
      Serial.println("Nhấn nút L1");
      mode = !mode;
      if (mode == 1) { speed = 255; speed6 = 240; }
      if (mode == 0) { speed = 200; speed6 = 200; }
      }

    // R1: bật/tắt lô cuộn bóng (planet + lô lấy bóng trên).
    if (ps2x.ButtonPressed(PSB_R1))
      {
      Serial.println("Nhấn nút R1");
      Get_Ball = !Get_Ball;
      if (Get_Ball == 1)
        {
        On_GetBall_Top();
        On_Planet(Speed_planet);
        }
      else if (Get_Ball == 0)
        {
        Off_GetBall_Top();
        Off_Planet();
        }
      }

    // R2: bật/tắt lô bắn bóng dưới.
    if (ps2x.ButtonPressed(PSB_R2))
      {
      Serial.println("Nhấn nút R2");
      Shooting_Ball = !Shooting_Ball;
      if (Shooting_Ball == 1)
        {
        Ball_Shooting_Below(OPEN_SPEED_BELOW);
        }
      else if (Shooting_Ball == 0)
        {
        Off_Shooting_Blow();
        }
      }

    // L2: đổi chiều lô bắn trên.
    if (ps2x.ButtonPressed(PSB_L2))
      {
      Serial.println("Nhấn nút L2");
      Dir_Shooting_Top = !Dir_Shooting_Top;
      }

    // CROSS: chạy tự động.
    if (ps2x.ButtonPressed(PSB_CROSS))
      {
      Serial.println("Nhấn nút CROSS");
      timer1 = millis();
      Auto = 1;
      }

    // SQUARE: bật/tắt lô bắn bóng trên.
    if (ps2x.ButtonPressed(PSB_SQUARE))
      {
      Serial.println("Nhấn nút SQUARE");
      a = !a;
      if (a == 0) { Ball_Shooting_Top(Speed_Shooting_Top); }
      if (a == 1) { Off_Shooting_Top(); }
      }

    // CIRCLE: reset encoder, reset bước tự động.
    if (ps2x.ButtonPressed(PSB_CIRCLE))
      {
      Serial.println("Nhấn nút CIRCLE");
      encoder_count = 0;
      Auto = 0;
      Buoc = 0;
      }

    // TRIANGLE: chọn tốc độ bắn cho silo trung tâm.
    if (ps2x.ButtonPressed(PSB_TRIANGLE))
      {
      Serial.println("Nhấn nút TRIANGLE");
      Speed_Shooting_Below = SILO_TT_SPEED_BELOW;
      Speed_Shooting_Top   = SILO_TT_SPEED_TOP;
      }

    // START: chỉ in debug.
    if (ps2x.ButtonPressed(PSB_START))
      {
      Serial.println("Nhấn nút START");
      }

    // SELECT: chọn tốc độ bắn cho silo LOW.
    if (ps2x.ButtonPressed(PSB_SELECT))
      {
      Serial.println("Nhấn nút SELECT");
      Speed_Shooting_Below = SILO_LOW_SPEED_BELOW;
      Speed_Shooting_Top   = SILO_LOW_SPEED_TOP;
      }
  }
