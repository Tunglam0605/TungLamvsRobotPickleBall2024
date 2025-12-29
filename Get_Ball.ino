/*
  Điều khiển cụm cuộn/lấy bóng.
*/

// Lô planet (cuộn dưới).
void On_Planet(uint8_t dutyZ)
  {
    OCR2B = dutyZ; // PWM cho lô planet (Timer2B).
  }

void Off_Planet()
  {
    OCR2B = 0; // Tắt lô planet.
  }

// Lô lấy bóng trên.
void On_GetBall_Top()
  {
    OCR2A = 255; // PWM cho lô lấy bóng trên (Timer2A).
    PORTL |=  (1 << PL6); // Đặt chiều quay 1.
    PORTL &= ~(1 << PL0); // Đặt chiều quay 2 (ngược lại).
  }

void Off_GetBall_Top()
  {
    OCR2A = 0; // Tắt PWM lô lấy bóng.
    PORTL &= ~(1 << PL6);
    PORTL &= ~(1 << PL0); // Đưa chân DIR về mức an toàn.
  }
