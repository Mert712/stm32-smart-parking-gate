# Hardware Wiring & Breadboard Power Distribution

This project builds directly on the verified **STM32F407VG Discovery** peripheral configuration from [`SmartParkingGate.ioc`](../firmware/SmartParkingGate.ioc) (identical pinout to `Lab6Servo`).

## STM32F407VG Pinout Table

| Module | Signal / Function | STM32 Pin | Peripheral / Mode | Notes |
|---|---|---|---|---|
| **SSD1306 128×64 OLED** | SDA | `PB7` | `I2C1_SDA` (400 kHz) | 3.3V logic & supply |
| **SSD1306 128×64 OLED** | SCL | `PB8` | `I2C1_SCL` (400 kHz) | 3.3V logic & supply |
| **HC-SR04 Ultrasonic** | TRIG | `PB6` | `TIM4_CH1` (PWM) | Periodic trigger pulse |
| **HC-SR04 Ultrasonic** | ECHO | `PA15` | `TIM2_CH1` (IC Reset) | Use voltage divider if driving at 5V |
| **SG90 Servo Motor** | PWM Signal | `PB4` | `TIM3_CH1` (50 Hz PWM) | `CCR1`: `50` (closed) ↔ `100` (open) |
| **DHT22 Sensor** | DATA | `PB9` | GPIO + `TIM1` (1 µs) | 3.3V supply + pull-up resistor |
| **LIS3DSH Accelerometer** | SCK / MISO / MOSI | `PA5` / `PA6` / `PA7` | `SPI1` (Onboard) | No external wiring needed |
| **LIS3DSH Accelerometer** | CS / INT1 | `PE3` / `PE0` | GPIO / `EXTI0` | Seismic/vibration trigger |
| **Status LEDs** | G / O / R / B | `PD12`–`PD15` | GPIO Output (Onboard) | Mode & emergency indicators |

## 400-Pin Half-Size Breadboard Layout (Inside Gatehouse)

Placing a **400-pin half-size breadboard** (~8.5 × 5.5 cm) inside the gatehouse enclosure (minimum internal footprint ~10 × 7 cm with a removable roof) eliminates soldering and keeps external wiring tidy:

| Breadboard Power Rail | Voltage | Connected Modules |
|---|---|---|
| **Top Rail (`+` / `–`)** | **5V + GND** | SG90 Servo (`VCC`/`GND`), HC-SR04 Ultrasonic (`VCC`/`GND`) |
| **Bottom Rail (`+` / `–`)** | **3.3V + GND** | SSD1306 128×64 OLED (`VCC`/`GND`), DHT22 (`VCC`/`GND`) |

> **Important:** Always bridge the top `GND (–)` rail and bottom `GND (–)` rail together with a short jumper wire so all modules share a common ground reference with the STM32F407VG Discovery board.
