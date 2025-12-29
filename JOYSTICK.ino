/*
  Xử lý joystick tay cầm PS2 để điều khiển di chuyển.
*/

void Joystick()
    {
    // Đọc giá trị analog và đưa về vùng quanh 0.
    LX2 = ps2x.Analog(PSS_LX) - 128;
    LY2 = ps2x.Analog(PSS_LY) - 127;
    RX2 = ps2x.Analog(PSS_RX) - 128;
    RY2 = ps2x.Analog(PSS_RY) - 127;

    // Khi thả tay và không chạy auto -> phanh ABS.
    if (LX2 == 0 && LY2 == 0 && RX2 == 0 && RY2 == 0 && !Auto) { TUNGLAM_Control.ABS(speed); }

    // Điều khiển theo cần trái (dịch ngang/tiến/lùi).
    if (LX2 == 0 && LY2 == -127) { TUNGLAM_Control.moveForward(speed); }
    if (LX2 == 0 && LY2 ==  128) { TUNGLAM_Control.moveBackward(speed); }
    if (LX2 == 127 && LY2 == 0)  { TUNGLAM_Control.moveRightSide(speed); }
    if (LX2 == -128 && LY2 == 0) { TUNGLAM_Control.moveLeftSide(speed); }

    // Điều khiển theo cần phải (quay tại chỗ/tiến/lùi).
    if (RX2 == 127 && RY2 == 0)  { TUNGLAM_Control.moveRight(speed6); }
    if (RX2 == -128 && RY2 == 0) { TUNGLAM_Control.moveLeft(speed6); }
    if (RX2 == 0 && RY2 == -127) { TUNGLAM_Control.moveForward(speed); }
    if (RX2 == 0 && RY2 == 128)  { TUNGLAM_Control.moveBackward(speed); }

    // In giá trị joystick để debug.
    Serial.print(LX2);
    Serial.print("  ");
    Serial.print(LY2);
    Serial.print("  ");
    Serial.print(RX2);
    Serial.print("  ");
    Serial.println(RY2);

    // Các hướng chéo (tham khảo, đang tắt).
    // if (LX2 == -128 && LY2 == -127) {
    //   Serial.println("Tiến trái");
    //   TUNGLAM_Control.Forward_Left(speed);
    // }
    // if (LX2 == 127 && LY2 == -127) {
    //   Serial.println("Tiến phải");
    //   TUNGLAM_Control.Forward_Right(speed);
    // }
    // if (LX2 == -128 && LY2 == 128) {
    //   Serial.println("Lùi trái");
    //   TUNGLAM_Control.Backward_Left(speed);
    // }
    // if (LX2 == 127 && LY2 == 128) {
    //   Serial.println("Lùi phải");
    //   TUNGLAM_Control.Backward_Right(speed);
    // }
    delay(10); // Trễ nhỏ để ổn định.
    }
