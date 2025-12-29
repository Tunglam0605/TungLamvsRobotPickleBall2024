/*
  Điều khiển lô bắn bóng (trên/dưới).
*/

// Lô bắn trên.
void Ball_Shooting_Top(uint8_t dutyS)
  {
    // Chọn chiều lô bắn trên bằng 2 chân DIR.
    if (Dir_Shooting_Top == 1)
      {
      PORTL |=  (1 << PL2);
      PORTL &= ~(1 << PL4);
      }
    else if (Dir_Shooting_Top == 0)
      {
      PORTL |=  (1 << PL4);
      PORTL &= ~(1 << PL2);
      }
    OCR1B = dutyS; // PWM lô bắn trên (Timer1B).
  }

void Off_Shooting_Top()
  {
    PORTL &= ~((1 << PL4) | (1 << PL2)); // Tắt chân DIR.
    OCR1B = 0; // Tắt PWM lô bắn trên.
  }

// Lô bắn dưới.
void Ball_Shooting_Below(uint8_t dutySS)
  {
    OCR1A = dutySS; // PWM lô bắn dưới (Timer1A).
  }

void Off_Shooting_Blow()
  {
    OCR1A = 0; // Tắt PWM lô bắn dưới.
  }
