/*
  Chế độ tự động theo encoder (chu trình lấy/bắn bóng).
*/

void AUTO_ENCODER()
  {
    switch (Buoc)
    {
        case 0:
            Serial.println("Bước 0: Lùi và bật cuộn bóng");
            if (abs(encoder_count) < 3650) // Lùi đến mốc lấy bóng.
              {
              if (abs(encoder_count) < 2200)  TUNGLAM_Control.Lui(0xFF, 200, 0xFF, 200);
              if (abs(encoder_count) > 2200)
                {
                TUNGLAM_Control.Lui(180, 50, 180, 50);
                On_Planet(Speed_planet);
                On_GetBall_Top();
                }
              timer2 = millis(); // Lưu thời gian để tạo trễ ABS.
              }
            else // ABS: đảo chiều ngắn để phanh.
              {
              On_Planet(Speed_planet);
              On_GetBall_Top();
              TUNGLAM_Control.Tien(0xFF, 0xFF, 0xFF, 0xFF);
              if (millis() - timer2 > 75)
                {
                timer2 = millis();
                encoder_count = 0;
                Buoc = 1;
                }
              }
            break;

        case 1:
            Serial.println("Bước 1: Tiến bù sau khi lấy bóng");
            if (abs(encoder_count) < 75) // Tiến một đoạn ngắn.
              {
              On_Planet(Speed_planet);
              On_GetBall_Top();
              TUNGLAM_Control.Tien(0xFF, 0xFF, 240, 240);
              timer2 = millis();
              }
            else // ABS nhẹ để dừng.
              {
                TUNGLAM_Control.Lui(240, 240, 0xFF, 0xFF);
                if (millis() - timer2 > 50)
                {
                timer2 = millis();
                encoder_count = 0;
                Buoc = 2;
                }
              }
            break;

        case 2: // Quay 90 độ.
            Serial.println("Bước 2: Quay phải hướng vào thành");
            if (abs(encoder_count) < 600) // Quay đến mốc xung.
              {
              On_Planet(Speed_planet);
              On_GetBall_Top();
              TUNGLAM_Control.Phai(0xFF, 0xFF, 0xFF, 0xFF);
              timer2 = millis();
              }
            else // Dừng và chuyển bước.
              {
              timer2 = millis();
              encoder_count = 0;
              Buoc = 3;
              }
            break;

        case 3:
            Serial.println("Bước 3: Tiến chậm chạm CTHT lấy bóng");
            if (abs(encoder_count) < 500) // Tiến đến gần thành.
              {
              Ball_Shooting_Below(OPEN_SPEED_BELOW);
              TUNGLAM_Control.Tien(0xFF, 240, 0xFF, 240);
              timer2 = millis();
              }
            else // Tiến chậm đến khi CTHT tác động.
              {
               TUNGLAM_Control.Tien(90, 60, 90, 60);
              if (CTHT_TOP_LEFT == 0)
                {
                Ball_Shooting_Below(OPEN_SPEED_BELOW);
                TUNGLAM_Control.Lui(255, 255, 255, 255);
                if (millis() - timer2 > 50)
                  {
                  timer2 = millis();
                  encoder_count = 0;
                  Buoc = 4;
                  }
                }
              }
            break;

        case 4:
            Serial.println("Bước 4: Quay phải để set góc bắn");
                Ball_Shooting_Below(OPEN_SPEED_BELOW);
                TUNGLAM_Control.Phai(255, 255, 255, 255);
                if (millis() - timer2 > 75)
                  {
                  timer2 = millis();
                  encoder_count = 0;
                  Buoc = 5;
                  }
            break;

        case 5:
             Serial.println("Bước 5: Bắn bóng");
             TUNGLAM_Control.STOP();

             // Bật cả lô bắn trên/dưới theo tốc độ mở khóa.
             Ball_Shooting_Top(OPEN_SPEED_TOP);
             Ball_Shooting_Below(OPEN_SPEED_BELOW);

             if (millis() - timer2 > 6000)
              {
              Off_Shooting_Blow();
              Off_Shooting_Top();
              timer2 = millis();
              encoder_count = 0;
              Buoc = 6;
              }
            break;

        case 6:
            Serial.println("Bước 6: Lùi về lấy bóng");
            if (abs(encoder_count) < 250)
              {
                On_Planet(Speed_planet);
                On_GetBall_Top();
              TUNGLAM_Control.Lui(255, 255, 175, 255);
              timer2 = millis();
              }
            else
              {
              timer2 = millis();
              encoder_count = 0;
              Buoc = 8;
              }
            break;

          case 8:
            Serial.println("Bước 8: Kết thúc tự động");
                TUNGLAM_Control.STOP();
                timer2 = millis();
                encoder_count = 0;
            break;
    }
  }
