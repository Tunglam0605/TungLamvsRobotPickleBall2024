/*
  Xử lý ngắt công tắc hành trình (CTHT).
  Lưu ý: CTHT dùng INPUT_PULLUP -> mức 0 là đã chạm.
*/

// CTHT TOP: D20 (PD1) - trên phải.
void CTHT_TOP_RIGHT_EXT()
  {
    if (PIND & (1 << PD1))         CTHT_TOP_RIGHT = 1; // Chưa chạm.
    else if (!(PIND & (1 << PD1))) CTHT_TOP_RIGHT = 0; // Đã chạm.
  }

// CTHT TOP: D19 (PD2) - trên trái.
void CTHT_TOP_LEFT_EXT()
  {
    if (PIND & (1 << PD2))         CTHT_TOP_LEFT = 1; // Chưa chạm.
    else if (!(PIND & (1 << PD2))) CTHT_TOP_LEFT = 0; // Đã chạm.
  }

// CTHT RIGHT: D21 (PD0) - bên phải.
void CTHT_RIGHT_EXT()
  {
    if (PIND & (1 << PD0))         CTHT_RIGHT_TOP  = 1; // Chưa chạm.
    else if (!(PIND & (1 << PD0))) CTHT_RIGHT_TOP  = 0; // Đã chạm.
  }
