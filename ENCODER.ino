/*
  Xử lý encoder và điều kiện chạy tự động.
*/

// Hàm ngắt encoder: đếm xung theo pha B để xác định chiều quay.
void Encorder()
  {
    if (digitalRead(pha_B) == HIGH)
      {
      encoder_count += 1; // Quay thuận -> tăng xung.
      }
    else
      {
      encoder_count -= 1; // Quay nghịch -> giảm xung.
      }
  }

// Điều khiển vòng auto theo thời gian.
void Encoder_Controler()
  {
    // Trong 25 giây đầu: chạy AUTO_ENCODER nếu Auto đang bật.
    if (millis() - timer1 < 25000 && Auto && !Auto1) AUTO_ENCODER();

    // Sau 25 giây: tắt Auto để tránh chạy quá lâu.
    if (millis() - timer1 > 25000 && millis() - timer1 < 25100 && Auto) Auto = 0;
  }
