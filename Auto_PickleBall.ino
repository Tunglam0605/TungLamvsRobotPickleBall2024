/*
  Auto_PickleBall - Điều khiển cơ cấu nhặt và bắn bóng Pickleball
  Tác giả: Tùng Lâm Automatic
  Nền tảng: Arduino Mega 2560
  Ghi chú: Điều khiển tay cầm PS2 + chế độ tự động theo encoder và công tắc hành trình.
*/

  #include "PS2X_lib.h"                // Thư viện giao tiếp tay cầm PS2.
  #include <avr/io.h>                  // Định nghĩa thanh ghi AVR.
  #include <avr/interrupt.h>           // Hỗ trợ ngắt ngoài.
  #include <TungLam_Control_MotorV2.h> // Thư viện điều khiển motor Tùng Lâm.

// Khai báo đối tượng điều khiển motor.
  TungLam_Control_MotorV2 TUNGLAM_Control;

// Khai báo chân tay cầm PS2 (Arduino Mega 2560).
  #define PS2_DAT 50 // Chân DATA (MISO) từ tay cầm về Arduino.
  #define PS2_CMD 51 // Chân CMD (MOSI) từ Arduino ra tay cầm.
  #define PS2_SEL 53 // Chân ATT/SEL (SS) chọn tay cầm.
  #define PS2_CLK 52 // Chân CLK (SCK) đồng bộ xung.

// Biến tay cầm PS2.
  int LX, LY, RX, RY;       // Giá trị analog cần trái/phải (lần đọc 1).
  int LX2, LY2, RX2, RY2;   // Giá trị analog cần trái/phải (lần đọc 2).
  PS2X ps2x;                // Đối tượng đọc tay cầm PS2.
  int error = 0;            // Mã lỗi cấu hình tay cầm.
  byte type = 0;            // Loại tay cầm PS2.
  byte vibrate = 0;         // Mức rung gửi về tay cầm.

// Biến điều khiển di chuyển động cơ bánh xe.
  uint8_t State_DC10 = 0;   // Trạng thái/bước thay đổi tốc độ động cơ DC.
  uint8_t pre;              // Nhớ hướng trước đó để phanh ABS giả.
  bool mode = false;        // Cờ đổi chế độ điều khiển/di chuyển.
  bool L2_State = false;    // Cờ chốt nút L2 (đổi trạng thái bắn).
  uint8_t speed;            // Tốc độ di chuyển cơ bản.
  uint8_t speed6;           // Tốc độ xoay tại chỗ.

// Khai báo công tắc hành trình giới hạn dưới của cụm step.
  #define LIMIT_BELOW_STEP 2 // CTHT giới hạn dưới của STEP.

// Khai báo chân encoder.
  #define pha_A 3 // Kênh A encoder.
  #define pha_B 4 // Kênh B encoder.

// Khai báo biến encoder.
  double   encoder_count   = 0; // Bộ đếm xung encoder.
  uint8_t  motor_direction = 0; // Quy ước hướng quay (0: dừng, 1: tiến, 2: lùi).
  uint8_t  Buoc  = 0;           // Bước hiện tại của chu trình tự động.
  double   vitri = 0;           // Vị trí hiện tại (tính theo xung).
  bool     Auto  = 0;           // Cờ chạy tự động tổng.
  bool     Auto1 = 0;           // Cờ chạy tự động tạm (silo).
  uint8_t  LFS   = 0;           // Bước bật/tắt silo.
  unsigned long timer1, timer2; // Timer cho các bước tự động.
  unsigned long timer3, timer4; // Timer cho các bước tự động khác.

  double X1 = 3500; // Số xung trục X: lùi lần 1 để lấy bóng.
  double X2 = 500;  // Số xung trục X: tiến lần 2 thoát khỏi ổ lấy bóng.
  double Z1 = 405;  // Số xung quay lần 1 hướng về silo.
  double Y1 = 800;  // Số xung tiến lần 1 đến thành.
  double X3 = 100;  // Số xung dịch ngang phải khi lấy bóng.
  double X4 = 683;  // Mốc vị trí silo phải.
  double X5 = 1190; // Mốc vị trí silo trung tâm.
  double X6 = 2063; // Mốc vị trí silo trái.

// Tốc độ bắn bóng silo LOW.
  uint8_t SILO_LOW_SPEED_BELOW = 128; // Tốc độ cuộn dưới.
  uint8_t SILO_LOW_SPEED_TOP   = 255; // Tốc độ cuộn trên.

// Tốc độ bắn bóng silo trung tâm.
  uint8_t SILO_TT_SPEED_BELOW = 138;  // Tốc độ cuộn dưới.
  uint8_t SILO_TT_SPEED_TOP   = 255;  // Tốc độ cuộn trên.

// Tốc độ mở/hạ cửa (khóa).
  uint8_t OPEN_SPEED_BELOW = 103; // Tốc độ cơ cấu dưới.
  uint8_t OPEN_SPEED_TOP   = 255; // Tốc độ cơ cấu trên.

// CTHT (Công Tắc Hành Trình).
  bool CTHT_TOP_RIGHT  = 0; // Trạng thái CTHT trên phải.
  bool CTHT_TOP_LEFT   = 0; // Trạng thái CTHT trên trái.
  bool CTHT_RIGHT_TOP  = 0; // Trạng thái CTHT bên phải trên.
  bool CTHT_RIGHT_NTOP = 0; // Trạng thái CTHT bên phải dưới.
  bool CTHT_STEP       = 0; // Trạng thái CTHT cụm step.

// Planet/PID.
  uint8_t duty;       // Duty PWM hiện tại của planet.
  uint8_t max = 240;  // Giới hạn duty tối đa.
  bool Planet = 0;    // Cờ bật/tắt planet.

// Khai báo công tắc hành trình TOP.
  #define LIMIT_TOP_RIGHT 20 // CTHT pin 20 (trên phải).
  #define LIMIT_TOP_LEFT  19 // CTHT pin 19 (trên trái).

// Khai báo công tắc hành trình bên phải.
  #define LIMIT_RIGHT_TOP  21 // CTHT pin 21 (bên phải trên).
  #define LIMIT_RIGHT_NTOP 17 // CTHT pin 17 (bên phải dưới).

// Khai báo cảm biến quang.
  #define CB_Quang 18          // Cảm biến quang pin 18.
  bool Looking_silo = false;  // Cờ đang dò/nhận dạng silo.

// Tham số điều khiển STEP.
  int delayTime = 350;   // Thời gian giữa các bước (micro giây).
  int pauseTime = 500;   // Thời gian nghỉ giữa các vòng quay (ms).
  unsigned long key;     // Biến phụ lưu thời gian/phím.

  volatile bool stopForward1  = false; // Đánh dấu dừng khi STEP1 quay thuận.
  volatile bool stopBackward1 = false; // Đánh dấu dừng khi STEP1 quay nghịch.

// Biến điều khiển trung gian.
  bool Get_Ball = false;          // Bật cơ cấu lấy bóng.
  bool Shooting_Ball = false;     // Bật lô bắn bóng.
  bool BallShooting = false;      // Trạng thái đang bắn bóng.
  bool Dir_Shooting_Top = false;  // Chiều lô bắn trên.

// Tốc độ lô bắn.
  uint8_t Speed_planet         = 255; // Tốc độ planet.
  uint8_t Speed_Shooting_Top   = 255; // Tốc độ lô bắn trên.
  uint8_t Speed_Shooting_Below = 75;  // Tốc độ lô bắn dưới.

// Mode nút nhấn.
  bool BT_Left = 0;     // Trạng thái nút trái.
  bool BT_Ringht = 0;   // Trạng thái nút phải.
  bool BT_R3;           // Trạng thái nút R3.
  bool a = 0;           // Cờ phụ.
  bool RunAuto = 0;     // Cờ đang chạy tự động.

// Hàm khởi tạo, chạy 1 lần khi bật nguồn/reset.
void setup() {
  // Khởi tạo Serial để debug.
  Serial.begin(115200);

  // Khởi tạo TUNGLAM_Control ở chế độ tần số thấp (~976.56 Hz).
  TUNGLAM_Control.Mode0();

  // Timer1 (chân 11, 12): điều khiển lô bắn bóng trên/dưới.
  TUNGLAM_Control.Init_Timer1(0, 0);

  // Timer2 (chân 9, 10): điều khiển lô quấn băng trên và planet dưới.
  TUNGLAM_Control.Init_Timer2(0, 0);

  // Cấu hình công tắc hành trình CTHT TOP.
  pinMode(LIMIT_TOP_RIGHT, INPUT_PULLUP); // CTHT trên phải.
  pinMode(LIMIT_TOP_LEFT,  INPUT_PULLUP); // CTHT trên trái.

  // Cấu hình công tắc hành trình CTHT RIGHT.
  pinMode(LIMIT_RIGHT_TOP , INPUT_PULLUP); // CTHT bên phải trên.
  pinMode(LIMIT_RIGHT_NTOP, INPUT_PULLUP); // CTHT bên phải dưới.

  // Cấu hình ngắt CTHT TOP.
  attachInterrupt(digitalPinToInterrupt(LIMIT_TOP_RIGHT), CTHT_TOP_RIGHT_EXT, CHANGE);
  attachInterrupt(digitalPinToInterrupt(LIMIT_TOP_LEFT) , CTHT_TOP_LEFT_EXT , CHANGE);

  // Cấu hình ngắt CTHT RIGHT.
  attachInterrupt(digitalPinToInterrupt(LIMIT_RIGHT_TOP), CTHT_RIGHT_EXT, CHANGE);

  // Cấu hình encoder.
  pinMode(pha_A, INPUT_PULLUP); // Kênh A encoder.
  pinMode(pha_B, INPUT_PULLUP); // Kênh B encoder.
  attachInterrupt(digitalPinToInterrupt(pha_A), Encorder, FALLING); // Đếm xung.

  // STEP: PL7 (D42) ENA, PL5 (D44) DIR, PL3 (D46) PUL.
  DDRL  |= (1 << PL3) | (1 << PL5) | (1 << PL7); // Đặt các chân STEP là OUTPUT.
  PORTL |= (1 << PL7);                           // Đặt ENA ở mức HIGH theo mạch.

  // Cấu hình chân DIR Ball_Shooting Top (PL2/PL4 = D47/D45).
  DDRL |= (1 << PL2) | (1 << PL4);

  // Cấu hình chân DIR Get Ball TOP (PL0/PL6 = D49/D43).
  DDRL |= (1 << PL0) | (1 << PL6); // PL6: chiều thuận, PL0: chiều nghịch.

  // Cấu hình tay cầm PS2.
  Serial.print("Search Controller..");
  do {
    // Thiết lập: GamePad(clock, command, attention, data, Pressures?, Rumble?).
    error = ps2x.config_gamepad(PS2_CLK, PS2_CMD, PS2_SEL, PS2_DAT, true, true);
    if (error == 0) {
      Serial.println("\nConfigured successful ");
      break; // Thoát vòng lặp khi cấu hình thành công.
    } else {
      Serial.println("No");
      TUNGLAM_Control.STOP(); // Dừng động cơ để an toàn.
      delay(100);             // Chờ rồi thử lại.
    }
  } while (1);

  // Đọc loại tay cầm.
  type = ps2x.readType();
  switch (type) {
    case 0:
      Serial.println("Unknown Controller type found ");
      break;
    case 1:
      Serial.println("DualShock Controller found ");
      break;
    case 2:
      Serial.println("GuitarHero Controller found ");
      break;
    case 3:
      Serial.println("Wireless Sony DualShock Controller found ");
      break;
  }

  // Đọc tay cầm vài lần để ổn định.
  ps2x.read_gamepad(true, 200);
  delay(200);
  ps2x.read_gamepad(false, 200);
  delay(300);
  ps2x.read_gamepad(true, 200);
  delay(200);
}

// Vòng lặp chính, chạy liên tục.
void loop() {
  ps2x.read_gamepad(false, vibrate); // Đọc dữ liệu tay cầm.
  Butom();                           // Xử lý nút nhấn.
  Joystick();                        // Xử lý cần analog.
  Encoder_Controler();               // Cập nhật và điều khiển theo encoder.

  // Nếu chưa chạy tự động và tất cả CTHT chưa tác động thì bắt đầu chu trình auto.
  if (!RunAuto && CTHT_TOP_RIGHT == 0 && CTHT_TOP_LEFT == 0 && CTHT_RIGHT_TOP == 0) {
    timer1 = millis(); // Lưu mốc thời gian bắt đầu.
    Auto = 1;          // Bật cờ tự động.
    RunAuto = 1;       // Đánh dấu đang chạy tự động.
    encoder_count = 0; // Reset đếm xung encoder.
  }
}
