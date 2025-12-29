<div align="center">
  <h1>Auto_PickleBall</h1>
  <p><strong>Hệ thống nhặt và bắn bóng Pickleball điều khiển bằng PS2</strong></p>
  <p>Tự động theo encoder + công tắc hành trình, điều khiển PWM bằng thư viện Tùng Lâm</p>
  <p>Tác giả: Tùng Lâm Automatic</p>
  <p>
    <img src="https://img.shields.io/badge/Board-Arduino%20Mega%202560-0B7C3E" />
    <img src="https://img.shields.io/badge/Input-PS2%20Gamepad-1D4ED8" />
    <img src="https://img.shields.io/badge/Sensors-Encoder%20%2B%20Limit%20Switch-DC2626" />
    <img src="https://img.shields.io/badge/Control-PWM%20Timer1%2F2-F97316" />
  </p>
</div>

---

## Giới thiệu
Dự án Auto_PickleBall là code thử nghiệm điều khiển cơ cấu nhặt và bắn bóng Pickleball. Hệ thống đọc tay cầm PS2 để điều khiển thủ công, đồng thời có chế độ tự động dựa trên encoder và công tắc hành trình (CTHT). PWM được cấu hình qua thư viện `TungLam_Control_MotorV2`.

## Tính năng
- Điều khiển tay cầm PS2 (analog + nút).
- Chế độ tự động theo encoder và CTHT.
- Điều khiển nhiều cơ cấu: di chuyển, lấy bóng, lô bắn, step.
- PWM Timer1/Timer2 cho lô bắn và planet.

## Phần cứng chính
- Arduino Mega 2560.
- Tay cầm PS2 + module PS2.
- Driver động cơ DC + cơ cấu lô bắn.
- Driver step (ENA/DIR/PUL).
- Encoder (pha A/B).
- Công tắc hành trình + cảm biến quang.

## Sơ đồ chân đấu nối (Arduino Mega 2560)

### Tay cầm PS2
| PS2 Pin | Mega 2560 | Ghi chú |
| --- | --- | --- |
| DAT | D50 (MISO) | Data in |
| CMD | D51 (MOSI) | Command out |
| SEL | D53 (SS) | Chip select |
| CLK | D52 (SCK) | Clock |
| VCC | 5V (hoặc 3.3V tùy module) | Nguồn |
| GND | GND | Chung mass |

### Encoder
| Encoder | Mega 2560 | Ghi chú |
| --- | --- | --- |
| Pha A | D3 | Ngắt ngoài |
| Pha B | D4 | Đọc hướng |

### Công tắc hành trình + cảm biến
| Thiết bị | Mega 2560 | Ghi chú |
| --- | --- | --- |
| LIMIT_TOP_RIGHT | D20 | CTHT trên phải |
| LIMIT_TOP_LEFT | D19 | CTHT trên trái |
| LIMIT_RIGHT_TOP | D21 | CTHT bên phải trên |
| LIMIT_RIGHT_NTOP | D17 | CTHT bên phải dưới |
| CB_Quang | D18 | Cảm biến quang |

### Step + cơ cấu phụ (PORTL)
| Tín hiệu | Mega 2560 | Ghi chú |
| --- | --- | --- |
| STEP_ENA | D42 (PL7) | Enable driver step |
| STEP_DIR | D44 (PL5) | Chiều quay |
| STEP_PUL | D46 (PL3) | Xung bước |
| DIR_BALL_TOP_1 | D47 (PL2) | Chiều lô bắn trên |
| DIR_BALL_TOP_2 | D45 (PL4) | Chiều lô bắn trên |
| DIR_GET_BALL_1 | D49 (PL0) | Chiều lấy bóng |
| DIR_GET_BALL_2 | D43 (PL6) | Chiều lấy bóng |

### PWM qua thư viện Tùng Lâm
| Timer | Mega 2560 | Ghi chú |
| --- | --- | --- |
| Timer1 | D11, D12 | Lô bắn trên/dưới |
| Timer2 | D9, D10 | Lô quấn băng + planet |

## Thư viện cần thiết
- `PS2X_lib` (PS2X Library by Bill Porter).
- `TungLam_Control_MotorV2` (thư viện nội bộ).

## Cách nạp
1. Mở `Auto_PickleBall/Auto_PickleBall.ino` trong Arduino IDE.
2. Cài đủ thư viện cần thiết.
3. Chọn board `Arduino Mega 2560` và cổng COM phù hợp.
4. Upload và kiểm tra tay cầm PS2.

## Ghi chú vận hành
- Đảm bảo nguồn động cơ và Arduino chung GND.
- Kiểm tra logic CTHT (INPUT_PULLUP) trước khi chạy tự động.
- Nếu cơ cấu step chạy ngược, đảo dây DIR hoặc đảo logic trong code.

## Tác giả
Tùng Lâm Automatic

